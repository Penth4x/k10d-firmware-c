#!/usr/bin/env python3
r"""Hardware Keypad & RAW Capture Gate: verify live Companion CPU Packet 'A' button polling
and real RAW capture on custom/lvgl-lua-poc using real QEMU companion hardware keys ONLY.

Drives: F (Fn compass) -> M (Rec Mode Menu) -> Enter (switch JPEG->RAW) -> M (Status) ->
        Space (shutter release -> real 15.5 MB 12-bit RAW written to C:\DCIM\100PENTX\) ->
        D ([|>] Playback -> opens newly captured RAW EXIF sheet).
Verifies every keypress renders a new screen, a real valid TIFF/EP RAW file (15,493,120 B)
is written to SD with ZERO .JPG written, and optionally exports the Status PNG.
"""
import os
import shutil
import struct
import subprocess
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO, "scripts"))
import frames as FR

QEMU = os.environ.get("K10D_QEMU", "/home/memorai/qemu-frn/build/qemu-system-frn")
FW   = os.environ.get("K10D_FW", os.path.join(REPO, "custom-out", "k10d_custom_lvgl_lua.BIN"))
OUT_STATUS_PNG = os.environ.get("K10D_HW_STATUS_PNG", "")


def check_raw_on_fat16(card_path: str):
    img = open(card_path, "rb").read()
    part0 = img[446:462]
    lba = struct.unpack_from("<I", part0, 8)[0] if img[510:512] == b"\x55\xaa" and part0[4] != 0 else 0
    off = lba * 512
    bps, spc, res, nfats, nroot = struct.unpack_from("<HBHBH", img, off + 11)
    spf = struct.unpack_from("<H", img, off + 22)[0]
    fat0 = off + res * bps
    rdir = off + (res + nfats * spf) * bps
    data0 = rdir + ((nroot * 32 + bps - 1) // bps) * bps
    csize = spc * bps

    def read_dir(start_clus):
        buf = bytearray()
        c = start_clus
        while 2 <= c < 0xFFF8:
            co = data0 + (c - 2) * csize
            buf.extend(img[co : co + csize])
            c = struct.unpack_from("<H", img, fat0 + 2 * c)[0]
        return bytes(buf)

    def find_entry(dir_bytes, name83):
        for i in range(0, len(dir_bytes), 32):
            e = dir_bytes[i : i + 32]
            if e[0] == 0:
                break
            if e[:11] == name83:
                return struct.unpack_from("<H", e, 26)[0], struct.unpack_from("<I", e, 28)[0]
        return None

    dcim = find_entry(img[rdir:data0], b"DCIM       ")
    assert dcim, "DCIM directory not created!"
    pentx = find_entry(read_dir(dcim[0]), b"100PENTX   ")
    assert pentx, "100PENTX directory not created!"
    pentx_b = read_dir(pentx[0])
    files = []
    for i in range(0, len(pentx_b), 32):
        e = pentx_b[i : i + 32]
        if e[0] == 0:
            break
        if e[0] == 0xE5 or e[11] == 0x0F or e[0] == 0x2E:
            continue
        nm = e[:8].decode().strip() + "." + e[8:11].decode().strip()
        cl = struct.unpack_from("<H", e, 26)[0]
        sz = struct.unpack_from("<I", e, 28)[0]
        files.append((nm, cl, sz))
    assert any(n.endswith(".DNG") or n.endswith(".PEF") for n, _, _ in files), f"No RAW written: {files}"
    assert not any(n.endswith(".JPG") for n, _, _ in files), f"Unexpected JPG in RAW-only mode: {files}"
    rnm, rcl, rsz = files[0]
    assert rsz > 15493120, f"Expected RAW with embedded JPEG preview (>15493120 B), got {rsz}"
    hdr = img[data0 + (rcl - 2) * csize : data0 + (rcl - 2) * csize + 1024]
    assert hdr[:4] == b"MM\x00\x2a", f"Bad TIFF magic {hdr[:4]!r}"
    nifd = struct.unpack_from(">H", hdr, 8)[0]
    tags = [struct.unpack_from(">H", hdr, 10 + i * 12)[0] for i in range(nifd)]
    assert tags == sorted(tags), f"IFD0 tags not sorted ascending: {tags}"
    # Verify IFD1 embedded preview JPEG pointer (0x0201 / 0x0202) and valid SOI marker!
    ifd1_off = struct.unpack_from(">I", hdr, 10 + nifd * 12)[0]
    assert 8 < ifd1_off < 1000, f"Expected IFD1 preview pointer in RAW header, got {ifd1_off}"
    n1 = struct.unpack_from(">H", hdr, ifd1_off)[0]
    ifd1_tags = {}
    for i in range(n1):
        t, ty, cnt, val = struct.unpack_from(">HHII", hdr, ifd1_off + 2 + i * 12)
        ifd1_tags[t] = val
    assert 0x0201 in ifd1_tags and 0x0202 in ifd1_tags, f"Missing preview JPEG tags in IFD1: {ifd1_tags}"
    joff, jlen = ifd1_tags[0x0201], ifd1_tags[0x0202]
    assert joff == 1024 and jlen >= 128, f"Bad preview JPEG offset/len: {joff}/{jlen}"
    jhead = img[data0 + (rcl - 2) * csize + joff : data0 + (rcl - 2) * csize + joff + 2]
    assert jhead == b"\xff\xd8", f"Expected JPEG SOI at RAW+1024, got {jhead!r}"
    return rnm, rsz, nifd


def main():
    tmp = tempfile.mkdtemp(prefix="k10d_hw_keypad_")
    try:
        fdir = os.path.join(tmp, "frames")
        sd = os.path.join(tmp, "sd128.img")
        # 128 MB FAT16 SD card (fits full 15.5 MB 12-bit RAW frames)
        dummy = os.path.join(tmp, "README.TXT")
        open(dummy, "w").write("K10D HW Keypad Gate\n")
        subprocess.run(
            [sys.executable, os.path.join(REPO, "scripts", "make_fat_card.py"),
             "--mbr", sd, "128", f"{dummy}=README.TXT"],
            check=True, stdout=subprocess.DEVNULL,
        )
        env = dict(
            os.environ,
            FRN_COMPANION="1",
            FRN_CAP_MODEL="1",
            FRN_SD=sd,
            FRN_CARD_SLOT="1",
            FRN_FRAMES=fdir,
        )
        script = (
            "insns=150000000~160000000:key=f;"
            "insns=60000000~70000000:key=m;"
            "insns=60000000~70000000:key=ret;"
            "insns=60000000~70000000:key=m;"
            "insns=60000000~70000000:key=spc;"
            "insns=300000000~320000000:key=d;"
            "insns=80000000~90000000:exit"
        )
        subprocess.run(
            [sys.executable, os.path.join(REPO, "scripts", "input_run.py"),
             FW, os.path.join(tmp, "run"), script, "--timeout", "180", "--qemu", QEMU],
            env=env, capture_output=True, text=True, check=True,
        )
        shots = FR.load(fdir)
        post_key = [s for s in shots if s[1] >= 130_000_000]
        hashes = [s[2] for s in post_key]
        print(f"HW Keypad Gate: {len(shots)} total frames, {len(post_key)} post-keypress frames, {len(set(hashes))} unique hashes")
        assert len(post_key) >= 6, f"Expected >= 6 post-key frames, got {len(post_key)}"
        assert len(set(hashes)) >= 5, f"Expected >= 5 distinct screens, got {len(set(hashes))}"
        if OUT_STATUS_PNG and len(shots) >= 9:
            from PIL import Image
            Image.open(os.path.join(fdir, f"frame_{shots[8][0]:04d}.ppm")).save(OUT_STATUS_PNG)
        rnm, rsz, nifd = check_raw_on_fat16(sd)
        print(f"PASS: Live Companion CPU hardware keypad (F/M/Enter/Space/D) + real RAW {rnm} ({rsz} B, {nifd} IFD0 tags, 0 JPG) verified!")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    main()
