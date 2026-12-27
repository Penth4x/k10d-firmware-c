#!/usr/bin/env python3
"""Positive + Negative NOR Flash Settings Persistence Gate for custom/lvgl-lua-poc.

Verifies BOTH:
  Path A (Custom -> Save Settings via real hardware keys):
    1. Boot firmware -> press M -> Enter (change File Format JPEG->RAW, sid 0x51=1)
       -> Left (Custom tab) -> Up (Save Settings) -> Enter -> exit with FRN_FLASH_SAVE.
    2. POSITIVE: NOR sector 0x4000..0x5FFF MUST have changed bytes (blk0 0x4000..0x4343).
    3. ZERO COLLATERAL: 0 bytes changed outside 0x4000..0x5FFF across the entire 8 MiB flash.
    4. PER_UNIT IMMUTABILITY: 0x6000..0x7FFF, 0xF0000..0xFFFFF, 0x7E0000..0x7EFFFF byte-identical.
    5. COLD-BOOT RELOAD: Boot saved.bin fresh in QEMU and verify File Format == 1 (RAW) persisted!

  Path B (Hardware Power Switch P -> stock power_off_save_settings):
    Same 5 assertions using key=p (hardware power off) instead of Custom -> Save Settings.
"""
import os
import shutil
import subprocess
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO, "scripts"))
import frames as FR

QEMU = os.environ.get("K10D_QEMU", "/home/memorai/qemu-frn/build/qemu-system-frn")
FW   = os.environ.get("K10D_FW", os.path.join(REPO, "custom-out", "k10d_custom_lvgl_lua.BIN"))
SD_SRC = os.environ.get("K10D_SD", "/home/memorai/k10d-silicon-captures/s48_s49_diff_card.img")


def check_nor_diff(label: str, orig: bytes, after: bytes):
    assert len(orig) == len(after), f"[{label}] flash size changed: {len(orig)} vs {len(after)}"
    diffs = [i for i in range(len(orig)) if orig[i] != after[i]]
    in_nv = [i for i in diffs if 0x4000 <= i < 0x6000]
    outside_nv = [i for i in diffs if not (0x4000 <= i < 0x6000)]
    b0_diff = sum(1 for i in range(0x4000, 0x4344) if orig[i] != after[i])
    b1_diff = sum(1 for i in range(0x5000, 0x5108) if orig[i] != after[i])
    per_unit_ok = (
        orig[0x6000:0x8000] == after[0x6000:0x8000]
        and orig[0xF0000:0x100000] == after[0xF0000:0x100000]
        and orig[0x7E0000:0x7F0000] == after[0x7E0000:0x7F0000]
    )
    print(
        f"[{label}] total_diff={len(diffs)} in_nv(0x4000..0x5fff)={len(in_nv)} "
        f"(blk0={b0_diff}, blk1={b1_diff}) outside_nv={len(outside_nv)} per_unit_ok={per_unit_ok}"
    )
    assert len(in_nv) > 0 and b0_diff > 0, (
        f"[{label}] FAIL: NOR settings sector 0x4000..0x4343 was NOT written (0 bytes changed)!"
    )
    assert len(outside_nv) == 0, (
        f"[{label}] FAIL: {len(outside_nv)} bytes changed outside 0x4000..0x5FFF "
        f"(first=0x{outside_nv[0]:06x}, last=0x{outside_nv[-1]:06x})!"
    )
    assert per_unit_ok, f"[{label}] FAIL: PER_UNIT calibration region was modified!"
    print(f"[{label}] diff range: 0x{min(diffs):06x}..0x{max(diffs):06x}")


def verify_cold_boot_reload(label: str, saved_bin: str, orig_fw: str, sd_path: str):
    """Compare Rec Mode Menu frame hash after cold boot of saved_bin vs orig_fw.
    Because File Format changed from JPEG -> RAW, the Rec Mode Menu frame MUST differ from orig_fw,
    AND match a boot where File Format was explicitly stepped to RAW!"""
    tmp = tempfile.mkdtemp(prefix=f"k10d_reload_{label}_")
    try:
        def boot_menu_hash(fw_path: str, extra_key: str = ""):
            fdir = os.path.join(tmp, os.path.basename(fw_path) + ("_step" if extra_key else "_raw"))
            env = dict(
                os.environ,
                FRN_JIT="1",
                FRN_COMPANION="1",
                FRN_CAP_MODEL="1",
                FRN_SD=sd_path,
                FRN_CARD_SLOT="1",
                FRN_FRAMES=fdir,
            )
            script = "insns=220000000~230000000:key=m;"
            if extra_key:
                script += f"insns=60000000~70000000:{extra_key};"
            script += "insns=60000000~70000000:exit"
            subprocess.run(
                [sys.executable, os.path.join(REPO, "scripts", "input_run.py"),
                 fw_path, os.path.join(tmp, "run_" + os.path.basename(fdir)), script,
                 "--timeout", "90", "--qemu", QEMU],
                env=env, check=True, capture_output=True, text=True,
            )
            shots = FR.load(fdir)
            assert len(shots) >= 3, f"[{label}] cold boot rendered too few frames: {len(shots)}"
            return shots[-1][2]

        h_orig_jpeg = boot_menu_hash(orig_fw)
        h_orig_raw  = boot_menu_hash(orig_fw, "key=ret")
        h_saved     = boot_menu_hash(saved_bin)
        print(
            f"[{label}] cold-boot menu hashes: orig_jpeg={h_orig_jpeg[:10]} "
            f"orig_raw={h_orig_raw[:10]} saved_reload={h_saved[:10]}"
        )
        assert h_saved != h_orig_jpeg, (
            f"[{label}] FAIL: cold-booted saved.bin still shows default JPEG instead of persisted RAW!"
        )
        assert h_saved == h_orig_raw, (
            f"[{label}] FAIL: cold-booted saved.bin menu hash {h_saved[:10]} != expected RAW menu {h_orig_raw[:10]}!"
        )
        print(f"[{label}] COLD-BOOT RELOAD PASS: File Format=RAW survived full cold reboot!")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def run_path(label: str, script: str):
    tmp = tempfile.mkdtemp(prefix=f"k10d_nor_custom_{label}_")
    try:
        sd = os.path.join(tmp, "card.img")
        shutil.copy(SD_SRC, sd)
        saved = os.path.join(tmp, "saved.bin")
        fdir = os.path.join(tmp, "frames")
        env = dict(
            os.environ,
            FRN_JIT="1",
            FRN_COMPANION="1",
            FRN_CAP_MODEL="1",
            FRN_SD=sd,
            FRN_CARD_SLOT="1",
            FRN_FLASH_SAVE=saved,
            FRN_FRAMES=fdir,
        )
        subprocess.run(
            [sys.executable, os.path.join(REPO, "scripts", "input_run.py"),
             FW, os.path.join(tmp, "run"), script, "--timeout", "120", "--qemu", QEMU],
            env=env, check=True, capture_output=True, text=True,
        )
        assert os.path.exists(saved), f"[{label}] FAIL: FRN_FLASH_SAVE did not write {saved}!"
        orig = open(FW, "rb").read()
        after = open(saved, "rb").read()
        check_nor_diff(label, orig, after)
        verify_cold_boot_reload(label, saved, FW, sd)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def main():
    # Path A: Custom -> Save Settings (cam.settings_save())
    script_a = (
        "insns=220000000~230000000:key=m;"
        "insns=80000000~90000000:key=ret;"
        "insns=80000000~90000000:key=left;"
        "insns=80000000~90000000:key=up;"
        "insns=80000000~90000000:key=ret;"
        "insns=120000000~130000000:exit"
    )
    run_path("CUSTOM_SAVE_SETTINGS", script_a)

    # Path B: Hardware Power Switch P -> stock power_off_save_settings()
    script_b = (
        "insns=220000000~230000000:key=m;"
        "insns=80000000~90000000:key=ret;"
        "insns=80000000~90000000:key=p;"
        "insns=250000000~260000000:exit"
    )
    run_path("HW_POWER_OFF_P", script_b)
    print("=== PASS: BOTH NOR SETTINGS PERSISTENCE PATHS VERIFIED END-TO-END ===")


if __name__ == "__main__":
    main()
