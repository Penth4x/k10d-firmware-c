#!/usr/bin/env python3
"""
Pentax K10D NuCORE NDX-2240 TG Zero-Flash USB Host Controller.

Drives custom/kernels/nucore_tg_upload.c over USB CDC-ACM (/dev/ttyACM0) or a
qemu-frn Unix socket (--qemu-sock) with ZERO NOR reflashes and ZERO mechanical
shutter actuations.

Examples:
  # Silent read of Body #1 GPIO board straps (0x50000100..0x5000010f) for Ferro
  python3 scripts/nucore_tg_usb.py --port /dev/ttyACM0 ferro-strap

  # Upload built-in verified Bank B1 preset with word-for-word readback check
  python3 scripts/nucore_tg_usb.py --port /dev/ttyACM0 upload --preset single_field

  # Assemble, safety-check, upload, and verify any custom .tg source file
  python3 scripts/nucore_tg_usb.py --port /dev/ttyACM0 upload --tg custom/tg/bank_b1_roi_center.tg

  # Restore stock Bank B1 straight from NOR ROM 0x1059ba42 with readback check
  python3 scripts/nucore_tg_usb.py --port /dev/ttyACM0 restore
"""

from __future__ import annotations

import argparse
import os
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "custom"))
sys.path.insert(0, str(REPO / "scripts"))

import k10d_usb_ctl as ctl  # noqa: E402
import nucore_tg_asm as tg  # noqa: E402

PRESET_IDS = {
    "stock": 0,
    "single_field": 1,
    "vbin2x": 2,
    "vbin4x": 3,
    "roi_center": 4,
}
ROM_BANK_IDS = {"B1": 0, "B0": 1, "A": 2}


def send_lua(tr, expr: str) -> str:
    tr.drain()
    tr.write((expr + "\n").encode("utf-8"))
    return tr.read_line().decode("utf-8", "replace").rstrip("\r\n")


def open_transport(args):
    if args.qemu_sock:
        return ctl.QemuUsbCdcTransport(args.qemu_sock, timeout=args.timeout)
    return ctl.PosixSerialTransport(args.port, timeout=args.timeout)


def build_or_read_kernel(kernel_bin: str | None) -> bytes:
    if kernel_bin and os.path.exists(kernel_bin):
        return Path(kernel_bin).read_bytes()
    with tempfile.TemporaryDirectory(prefix="tg_kern_") as td:
        out_bin = Path(td) / "nucore_tg_upload.bin"
        subprocess.run(
            [
                sys.executable,
                str(REPO / "custom" / "build_ram_kernel.py"),
                str(REPO / "custom" / "kernels" / "nucore_tg_upload.c"),
                "--opt=-Os",
                "-o",
                str(out_bin),
            ],
            check=True,
        )
        return out_bin.read_bytes()


def load_kernel_over_usb(tr, blob: bytes) -> None:
    hex_str = blob.hex()
    r = send_lua(tr, "_TGK=''")
    if not r.startswith("OK"):
        raise RuntimeError(f"failed init _TGK: {r}")
    for i in range(0, len(hex_str), 400):
        chunk = hex_str[i:i + 400]
        r = send_lua(tr, f"_TGK=_TGK..'{chunk}'")
        if not r.startswith("OK"):
            raise RuntimeError(f"failed staging chunk {i}: {r}")
    r = send_lua(tr, "local ok,e=cam.ram_kernel_load_hex(_TGK); _TGK=nil; return tostring(ok)..' '..tostring(e)")
    if not r.startswith("true"):
        raise RuntimeError(f"cam.ram_kernel_load_hex failed: {r}")


def call_kernel(tr, op: int, a1: int, a2: int = 0, a3: int = 0) -> dict:
    lua = (
        f"local ok,ret,ms,err=cam.ram_kernel_call({op},{a1},{a2},{a3}); "
        "local r=cam.ram_kernel_regs(); "
        "return string.format('%s|%s|%s|%s|%d|%d|0x%08x|0x%04x|0x%04x|%d', "
        "tostring(ok),tostring(ret),tostring(ms),tostring(err),"
        "r[1],r[2],r[3]&0xffffffff,r[4]&0xffff,r[5]&0xffff,r[8])"
    )
    line = send_lua(tr, lua)
    parts = line.split("|")
    if len(parts) != 10:
        raise RuntimeError(f"unexpected kernel call response: {line!r}")
    return {
        "ok": parts[0] == "true",
        "ret": int(parts[1]) if parts[1].lstrip("-").isdigit() else parts[1],
        "ms": parts[2],
        "err": parts[3],
        "words": int(parts[4]),
        "mismatches": int(parts[5]),
        "first_mis": parts[6],
        "first_exp": parts[7],
        "r1400_after": parts[8],
        "timeouts": int(parts[9]),
    }


def cmd_ferro_strap(tr) -> int:
    # 100% silent read of 0x50000100..0x5000010f GPIO port registers
    lua = (
        "local t={}; for a=0x50000100,0x5000010f do "
        "t[#t+1]=string.format('%02x=%02x', a&0xff, cam.mmio_read8(a)) end; "
        "return table.concat(t,' ')"
    )
    res = send_lua(tr, lua)
    print("GPIO 0x50000100..0x5000010f:", res)
    return 0


def cmd_upload(tr, args, blob: bytes) -> int:
    load_kernel_over_usb(tr, blob)
    skip_bit = 1 if args.skip_verify else 0
    if args.tg:
        src = Path(args.tg).read_text(encoding="utf-8")
        words, _, bank_name = tg.assemble(src)
        errs, warns, _ = tg.verify_safety(words, bank_name=bank_name)
        for w in warns:
            print(f"WARN: {w}", file=sys.stderr)
        if errs:
            for e in errs:
                print(f"SAFETY ERROR: {e}", file=sys.stderr)
            return 1
        raw_be = struct.pack(f">{len(words)}H", *words)
        # Stage big-endian words into api->stage_buf via cam.ram_kernel_stage_hex if available,
        # or fall back to direct MMIO write to stage buffer — check availability first.
        raise_msg = send_lua(tr, "return tostring(type(cam.ram_kernel_stage_hex))")
        if raise_msg != "function":
            print(
                "Note: cam.ram_kernel_stage_hex not in current firmware; use --preset or stage via Lua",
                file=sys.stderr,
            )
            return 2
        hex_w = raw_be.hex()
        send_lua(tr, "_TGW=''")
        for i in range(0, len(hex_w), 400):
            send_lua(tr, f"_TGW=_TGW..'{hex_w[i:i+400]}'")
        send_lua(tr, "cam.ram_kernel_stage_hex(_TGW); _TGW=nil")
        bank_bit = 1 if bank_name.upper() == "A" else 0
        res = call_kernel(tr, 2, len(words), bank_bit | (skip_bit << 1), 0)
        label = f"custom {args.tg} (Bank {bank_name}, {len(words)}w)"
    else:
        pid = PRESET_IDS[args.preset]
        res = call_kernel(tr, 0, pid, skip_bit, 0)
        label = f"preset {args.preset} (id={pid})"

    print(f"UPLOAD {label}: {res}")
    return 0 if (res["ok"] and res["ret"] == 0 and res["mismatches"] == 0 and res["timeouts"] == 0) else 1


def cmd_restore(tr, args, blob: bytes) -> int:
    load_kernel_over_usb(tr, blob)
    bid = ROM_BANK_IDS[args.bank.upper()]
    skip_bit = 1 if args.skip_verify else 0
    res = call_kernel(tr, 1, bid, skip_bit, 0)
    print(f"RESTORE ROM Bank {args.bank.upper()}: {res}")
    return 0 if (res["ok"] and res["ret"] == 0 and res["mismatches"] == 0 and res["timeouts"] == 0) else 1


def cmd_verify(tr, args, blob: bytes) -> int:
    load_kernel_over_usb(tr, blob)
    pid = PRESET_IDS[args.preset]
    res = call_kernel(tr, 4, pid, 0, 0)
    print(f"VERIFY preset {args.preset}: {res}")
    return 0 if (res["ok"] and res["ret"] == 0 and res["mismatches"] == 0 and res["timeouts"] == 0) else 1


def main() -> int:
    ap = argparse.ArgumentParser(description="NuCORE NDX-2240 TG zero-flash USB host tool")
    ap.add_argument("--port", default="/dev/ttyACM0", help="Serial CDC-ACM port (default /dev/ttyACM0)")
    ap.add_argument("--qemu-sock", default=None, help="Connect to qemu-frn FRN_USB_SOCK instead of serial")
    ap.add_argument("--timeout", type=float, default=15.0)
    ap.add_argument("--kernel-bin", default=None, help="Prebuilt nucore_tg_upload.bin (auto-builds if omitted)")

    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("ferro-strap", help="Silent read of 0x50000100..0x5000010f GPIO strap bytes")

    p_up = sub.add_parser("upload", help="Upload Bank B1 preset or custom .tg microcode with readback verify")
    grp = p_up.add_mutually_exclusive_group(required=True)
    grp.add_argument("--preset", choices=list(PRESET_IDS.keys()))
    grp.add_argument("--tg", help="Custom .tg assembly source file")
    p_up.add_argument("--skip-verify", action="store_true")

    p_rst = sub.add_parser("restore", help="Restore stock TG bank straight from NOR ROM")
    p_rst.add_argument("--bank", default="B1", choices=["B1", "B0", "A"])
    p_rst.add_argument("--skip-verify", action="store_true")

    p_ver = sub.add_parser("verify", help="Read-only verify Chip 0 Bank B SRAM against a preset")
    p_ver.add_argument("--preset", default="stock", choices=list(PRESET_IDS.keys()))

    args = ap.parse_args()
    blob = None if args.cmd == "ferro-strap" else build_or_read_kernel(args.kernel_bin)

    tr = open_transport(args)
    try:
        if args.cmd == "ferro-strap":
            return cmd_ferro_strap(tr)
        if args.cmd == "upload":
            return cmd_upload(tr, args, blob)
        if args.cmd == "restore":
            return cmd_restore(tr, args, blob)
        if args.cmd == "verify":
            return cmd_verify(tr, args, blob)
    finally:
        tr.close()
    return 1


if __name__ == "__main__":
    sys.exit(main())
