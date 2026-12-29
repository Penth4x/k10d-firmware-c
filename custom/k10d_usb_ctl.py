#!/usr/bin/env python3
"""Pentax K10D PentH4X USB CDC-ACM Host Control & Live Lua 5.4 REPL CLI.

Works seamlessly with BOTH:
  - Real Pentax K10D hardware via Linux/macOS CDC-ACM serial port:
      python3 custom/k10d_usb_ctl.py --port /dev/ttyACM0 repl
      python3 custom/k10d_usb_ctl.py --port /dev/ttyACM0 upload MENU.LUA 'C:\\LUA\\MENU.LUA' --reload
  - QEMU virtual MB86S02 USB 2.0 HDC socket (FRN_USB_SOCK=/tmp/k10d_usb.sock):
      python3 custom/k10d_usb_ctl.py --sock /tmp/k10d_usb.sock info
      python3 custom/k10d_usb_ctl.py --sock /tmp/k10d_usb.sock ls 'C:\\'
      python3 custom/k10d_usb_ctl.py --sock /tmp/k10d_usb.sock exec '=cam.model()'
      python3 custom/k10d_usb_ctl.py --sock /tmp/k10d_usb.sock repl
"""
import argparse
import os
import select
import socket
import struct
import sys
import termios
import time

MSG_BUS_RESET = 0x01
MSG_SETUP     = 0x02
MSG_BULK_OUT  = 0x03
MSG_EP0_OUT   = 0x04

MSG_CONNECT   = 0x81
MSG_EP0_IN    = 0x82
MSG_BULK_IN   = 0x83
MSG_INT_IN    = 0x84
MSG_STALL     = 0x85


class QemuUsbCdcTransport:
    """Connects to qemu-frn-usb FRN_USB_SOCK and enumerates CDC-ACM."""

    def __init__(self, sock_path: str, timeout: float = 10.0):
        self.s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        self.s.settimeout(timeout)
        self.s.connect(sock_path)
        self._buf = bytearray()
        self._enumerate_cdc()

    def close(self):
        self.s.close()

    def _send_msg(self, mtype: int, ep: int, payload: bytes = b""):
        self.s.sendall(struct.pack("<BBH", mtype, ep, len(payload)) + payload)

    def _recv_exact(self, n: int) -> bytes:
        out = bytearray()
        while len(out) < n:
            chunk = self.s.recv(n - len(out))
            if not chunk:
                raise EOFError("QEMU USB socket closed")
            out.extend(chunk)
        return bytes(out)

    def _recv_expect(self, expected: int) -> bytes:
        while True:
            t, ep, length = struct.unpack("<BBH", self._recv_exact(4))
            pay = self._recv_exact(length) if length else b""
            if t == MSG_CONNECT:
                continue
            if t != expected:
                raise RuntimeError(f"Unexpected USB msg 0x{t:02x} ep={ep} len={len(pay)}")
            return pay

    def _ctrl_in(self, rt: int, req: int, val: int, idx: int, length: int) -> bytes:
        self._send_msg(MSG_SETUP, 0, struct.pack("<BBHHH", rt, req, val, idx, length))
        out = bytearray()
        while len(out) < length:
            pkt = self._recv_expect(MSG_EP0_IN)
            out.extend(pkt)
            if len(pkt) < 64:
                break
        return bytes(out)

    def _ctrl_out(self, rt: int, req: int, val: int, idx: int, data: bytes = b""):
        self._send_msg(MSG_SETUP, 0, struct.pack("<BBHHH", rt, req, val, idx, len(data)))
        if data:
            self._send_msg(MSG_EP0_OUT, 0, data)
        self._recv_expect(MSG_EP0_IN)

    def _enumerate_cdc(self):
        self._send_msg(MSG_BUS_RESET, 0)
        dev = self._ctrl_in(0x80, 0x06, 0x0100, 0, 18)
        vid, pid = struct.unpack_from("<HH", dev, 8)
        if vid != 0x0A17 or pid != 0x006E:
            raise RuntimeError(f"Expected CDC-ACM 0x0A17:0x006E, got 0x{vid:04x}:0x{pid:04x}")
        self._ctrl_out(0x00, 0x05, 7, 0)
        self._ctrl_out(0x00, 0x09, 1, 0)
        self._ctrl_out(0x21, 0x20, 0, 0, struct.pack("<IBBB", 115200, 0, 0, 8))
        self._ctrl_out(0x21, 0x22, 0x0003, 0)

    def drain(self):
        self._buf.clear()

    def write(self, data: bytes):
        for off in range(0, len(data), 512):
            self._send_msg(MSG_BULK_OUT, 2, data[off:off + 512])
            if len(data) > 1024 and ((off >> 9) & 1) == 1:
                time.sleep(0.004)

    def read_chunk(self) -> bytes:
        return self._recv_expect(MSG_BULK_IN)

    def read_line(self) -> bytes:
        while b"\n" not in self._buf:
            self._buf.extend(self.read_chunk())
        idx = self._buf.index(b"\n") + 1
        line = bytes(self._buf[:idx])
        del self._buf[:idx]
        return line

    def read_exact(self, n: int) -> bytes:
        while len(self._buf) < n:
            self._buf.extend(self.read_chunk())
        out = bytes(self._buf[:n])
        del self._buf[:n]
        return out


class PosixSerialTransport:
    """Zero-dependency POSIX /dev/ttyACM0 raw serial transport."""

    def __init__(self, port: str, timeout: float = 10.0):
        self.fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
        self.timeout = timeout
        self._buf = bytearray()
        attrs = termios.tcgetattr(self.fd)
        attrs[0] = 0
        attrs[1] = 0
        attrs[2] = termios.CS8 | termios.CREAD | termios.CLOCAL
        attrs[3] = 0
        attrs[4] = termios.B115200
        attrs[5] = termios.B115200
        attrs[6][termios.VMIN] = 1
        attrs[6][termios.VTIME] = 0
        termios.tcsetattr(self.fd, termios.TCSANOW, attrs)

    def close(self):
        os.close(self.fd)

    def drain(self):
        self._buf.clear()
        try:
            termios.tcflush(self.fd, termios.TCIFLUSH)
        except Exception:
            pass
        while True:
            r, _, _ = select.select([self.fd], [], [], 0.0)
            if not r:
                break
            try:
                if not os.read(self.fd, 4096):
                    break
            except BlockingIOError:
                break

    def write(self, data: bytes):
        view = memoryview(data)
        sent = 0
        while sent < len(data):
            _, w, _ = select.select([], [self.fd], [], self.timeout)
            if not w:
                raise TimeoutError("Serial write timeout")
            try:
                sent += os.write(self.fd, view[sent:])
            except BlockingIOError:
                continue

    def read_chunk(self) -> bytes:
        r, _, _ = select.select([self.fd], [], [], self.timeout)
        if not r:
            raise TimeoutError("Serial read timeout")
        data = os.read(self.fd, 4096)
        if not data:
            raise EOFError("Serial port closed")
        return data

    def read_line(self) -> bytes:
        while b"\n" not in self._buf:
            self._buf.extend(self.read_chunk())
        idx = self._buf.index(b"\n") + 1
        line = bytes(self._buf[:idx])
        del self._buf[:idx]
        return line

    def read_exact(self, n: int) -> bytes:
        while len(self._buf) < n:
            self._buf.extend(self.read_chunk())
        out = bytes(self._buf[:n])
        del self._buf[:n]
        return out


def cmd_single(tr, line: str) -> str:
    tr.drain()
    tr.write((line + "\n").encode("utf-8"))
    return tr.read_line().decode("utf-8", "replace").rstrip("\r\n")


def cmd_diag(tr) -> int:
    tr.drain()
    tr.write(b"!diag\n")
    while True:
        ln = tr.read_line().decode("utf-8", "replace").rstrip("\r\n")
        print(ln)
        if ln == "=== END DIAG ===":
            return 0


def cmd_ls(tr, directory: str):
    tr.drain()
    tr.write(f"!ls {directory}\n".encode("utf-8"))
    hdr = tr.read_line().decode("utf-8", "replace").rstrip("\r\n")
    print(hdr)
    if not hdr.startswith("OK "):
        return 1
    while True:
        ln = tr.read_line().decode("utf-8", "replace").rstrip("\r\n")
        if ln == "END":
            break
        print(ln)
    return 0


def cmd_cat(tr, path: str):
    tr.drain()
    tr.write(f"!cat {path}\n".encode("utf-8"))
    hdr = tr.read_line().decode("utf-8", "replace").rstrip("\r\n")
    if not hdr.startswith("OK "):
        print(hdr, file=sys.stderr)
        return 1
    nbytes = int(hdr.split()[1])
    rem = nbytes
    while rem > 0:
        if tr._buf:
            take = min(rem, len(tr._buf))
            sys.stdout.buffer.write(tr._buf[:take])
            del tr._buf[:take]
            rem -= take
        else:
            tr._buf.extend(tr.read_chunk())
    tail = tr.read_line()  # \r\n
    end = tr.read_line().decode("utf-8", "replace").strip()
    if end != "END":
        print(f"Warning: expected END, got {end!r} (tail={tail!r})", file=sys.stderr)
    sys.stdout.buffer.flush()
    return 0


def cmd_pull(tr, sd_path: str, local_path: str):
    tr.drain()
    t0 = time.monotonic()
    tr.write(f"!pull {sd_path}\n".encode("utf-8"))
    hdr = tr.read_line().decode("utf-8", "replace").rstrip("\r\n")
    if not hdr.startswith("OK "):
        print(hdr, file=sys.stderr)
        return 1
    nbytes = int(hdr.split()[1])
    got = 0
    with open(local_path, "wb") as f:
        while got < nbytes:
            if tr._buf:
                take = min(nbytes - got, len(tr._buf))
                f.write(tr._buf[:take])
                del tr._buf[:take]
                got += take
            else:
                tr._buf.extend(tr.read_chunk())
    tail = tr.read_line()  # \r\n
    end = tr.read_line().decode("utf-8", "replace").strip()
    if end != "END":
        print(f"Warning: expected END, got {end!r} (tail={tail!r})", file=sys.stderr)
        return 1
    dt = max(1e-3, time.monotonic() - t0)
    print(f"OK: pulled {nbytes} B ({nbytes / (1024.0 * dt):.1f} KB/s) -> {local_path}")
    return 0


def cmd_pull_all(tr, local_dir: str, ext_filter: str = "all", sd_dir: str = r"C:\DCIM\100PENTX"):
    os.makedirs(local_dir, exist_ok=True)
    esc_dir = sd_dir.replace("\\", "\\\\")
    raw = cmd_single(
        tr,
        f"local l=cam.list_dir('{esc_dir}','*.*',false) or {{}}; "
        "local t={}; for _,f in ipairs(l) do "
        "if f.name and not f.is_dir then t[#t+1]=f.name..'='..tostring(f.size or 0) end "
        "end; print(table.concat(t,' '))",
    )
    if raw.startswith("ERR:"):
        print(raw, file=sys.stderr)
        return 1
    want = None
    ef = ext_filter.lower()
    if ef == "jpg":
        want = (".jpg", ".jpeg")
    elif ef == "dng":
        want = (".dng",)
    elif ef == "pef":
        want = (".pef",)
    elif ef == "raw":
        want = (".dng", ".pef")

    entries = []
    for tok in raw.split():
        if "=" not in tok:
            continue
        nm, sz_s = tok.rsplit("=", 1)
        try:
            sz = int(sz_s)
        except ValueError:
            continue
        if want and not nm.lower().endswith(want):
            continue
        entries.append((nm, sz))
    entries.sort()
    if not entries:
        print(f"No matching files in {sd_dir} (filter={ext_filter})")
        return 0

    pulled = 0
    skipped = 0
    total_bytes = 0
    t0 = time.monotonic()
    for nm, sz in entries:
        dst = os.path.join(local_dir, nm)
        if os.path.exists(dst) and os.path.getsize(dst) == sz and sz > 0:
            print(f"SKIP: {nm} ({sz} B already synced)")
            skipped += 1
            continue
        sd_p = sd_dir.rstrip("\\") + "\\" + nm
        rc = cmd_pull(tr, sd_p, dst)
        if rc != 0:
            return rc
        pulled += 1
        total_bytes += os.path.getsize(dst)

    # Also sync Film Roll Journal C:\SHOTLOG.TXT if present on SD card
    has_log = cmd_single(tr, "print(cam.read_sd_file('C:\\\\SHOTLOG.TXT') and 'YES' or 'NO')")
    if has_log.strip() == "YES":
        cmd_pull(tr, r"C:\SHOTLOG.TXT", os.path.join(local_dir, "SHOTLOG.TXT"))

    dt = max(1e-3, time.monotonic() - t0)
    mb_s = total_bytes / (1024.0 * 1024.0 * dt)
    print(f"OK: pull-all complete -> {local_dir} ({pulled} pulled, {skipped} skipped, {total_bytes} B @ {mb_s:.2f} MB/s)")
    return 0


def cmd_upload(tr, local_path: str, sd_path: str, reload_ui: bool):
    t0 = time.monotonic()
    nbytes = os.path.getsize(local_path)
    resp = cmd_single(tr, f"!put {sd_path} {nbytes}")
    if not resp.startswith("READY "):
        print(resp, file=sys.stderr)
        return 1
    sent = 0
    with open(local_path, "rb") as f:
        while sent < nbytes:
            chunk = f.read(65536)
            if not chunk:
                break
            tr.write(chunk)
            sent += len(chunk)
    done = tr.read_line().decode("utf-8", "replace").rstrip("\r\n")
    dt = max(1e-3, time.monotonic() - t0)
    if nbytes >= 65536 and done.startswith("OK:"):
        print(f"{done} ({nbytes / (1024.0 * dt):.1f} KB/s)")
    else:
        print(done)
    if not done.startswith("OK:"):
        return 1
    if reload_ui:
        print(cmd_single(tr, "!reload"))
    return 0


def cmd_sync_recipes(tr, local_dir: str):
    import glob
    files = sorted(glob.glob(os.path.join(local_dir, "*.K10")) + glob.glob(os.path.join(local_dir, "*.k10")))
    if not files:
        print(f"ERR: no *.K10 files found in {local_dir}", file=sys.stderr)
        return 1
    ok_cnt = 0
    for fp in files:
        bn = os.path.basename(fp).upper()
        sd_path = f"C:\\RECIPES\\{bn}"
        rc = cmd_upload(tr, fp, sd_path, False)
        if rc != 0:
            return rc
        ok_cnt += 1
    print(cmd_single(tr, "if rescan_recipes then print('SCANNED', rescan_recipes()) end"))
    print(f"OK: synced {ok_cnt} .K10 recipes -> C:\\RECIPES\\")
    return 0


def cmd_artist(tr, name):
    if name is None:
        print(cmd_single(tr, "print(cam.artist and cam.artist() or '')"))
        return 0
    clean = "".join(ch for ch in name.strip() if 32 <= ord(ch) <= 126)[:39]
    payload = (clean + "\n").encode("ascii")
    resp = cmd_single(tr, f"!put C:\\ARTIST.TXT {len(payload)}")
    if not resp.startswith("READY "):
        print(resp, file=sys.stderr)
        return 1
    tr.write(payload)
    done = tr.read_line().decode("utf-8", "replace").rstrip("\r\n")
    if not done.startswith("OK:"):
        print(done, file=sys.stderr)
        return 1
    esc = clean.replace("\\", "\\\\").replace("'", "\\'")
    cur = cmd_single(tr, f"print(cam.artist('{esc}'))")
    print(f"OK: EXIF Artist set -> {cur!r} (saved to C:\\ARTIST.TXT)")
    return 0


def cmd_repl(tr):
    print("Connected to PENTAX K10D PentH4X USB CDC-ACM Lua 5.4 REPL (Ctrl-D to exit, !help for commands)")
    while True:
        try:
            line = input("k10d> ")
        except EOFError:
            print()
            return 0
        if not line.strip():
            continue
        if line.strip().startswith("!ls"):
            parts = line.strip().split(None, 1)
            cmd_ls(tr, parts[1] if len(parts) > 1 else "C:\\")
        elif line.strip().startswith("!cat "):
            cmd_cat(tr, line.strip().split(None, 1)[1])
        elif line.strip() == "!diag":
            cmd_diag(tr)
        else:
            print(cmd_single(tr, line))


def main():
    p = argparse.ArgumentParser(description="Pentax K10D PentH4X USB CDC-ACM CLI")
    g = p.add_mutually_exclusive_group(required=True)
    g.add_argument("--sock", help="QEMU FRN_USB_SOCK unix socket path")
    g.add_argument("--port", help="Real K10D CDC-ACM serial device (e.g. /dev/ttyACM0)")
    sub = p.add_subparsers(dest="cmd", required=True)
    sub.add_parser("info")
    sub.add_parser("diag")
    sub.add_parser("mem")
    sp_ls = sub.add_parser("ls")
    sp_ls.add_argument("dir", nargs="?", default="C:\\")
    sp_cat = sub.add_parser("cat")
    sp_cat.add_argument("path")
    sp_pull = sub.add_parser("pull")
    sp_pull.add_argument("sd_path")
    sp_pull.add_argument("local_file")
    sp_pa = sub.add_parser("pull-all", help="Sync all photos from C:\\DCIM\\100PENTX (+ SHOTLOG.TXT) to a local directory")
    sp_pa.add_argument("local_dir")
    sp_pa.add_argument("--ext", choices=["all", "jpg", "dng", "pef", "raw"], default="all")
    sp_pa.add_argument("--dir", default=r"C:\DCIM\100PENTX", dest="sd_dir")
    sp_up = sub.add_parser("upload", help="Upload file to SD (C:\\...) or zero-SD SDRAM target (ram:raw, ram:k10)")
    sp_up.add_argument("local_file")
    sp_up.add_argument("sd_path", help="SD path (e.g. C:\\FWDC162B.BIN) or ram:raw / ram:k10")
    sp_up.add_argument("--reload", action="store_true")
    sp_sr = sub.add_parser("sync-recipes")
    sp_sr.add_argument("local_dir")
    sp_art = sub.add_parser("artist")
    sp_art.add_argument("name", nargs="?", default=None)
    sp_run = sub.add_parser("run")
    sp_run.add_argument("sd_path")
    sub.add_parser("reload")
    sp_ex = sub.add_parser("exec")
    sp_ex.add_argument("lua")
    sp_md = sub.add_parser("mode")
    sp_md.add_argument("target", choices=["cdc", "msc", "off"])
    sub.add_parser("repl")

    args = p.parse_args()
    tr = QemuUsbCdcTransport(args.sock) if args.sock else PosixSerialTransport(args.port)
    try:
        if args.cmd == "info":
            print(cmd_single(tr, "!info"))
            return 0
        if args.cmd == "diag":
            return cmd_diag(tr)
        if args.cmd == "mem":
            print(cmd_single(tr, "!mem"))
            return 0
        if args.cmd == "ls":
            return cmd_ls(tr, args.dir)
        if args.cmd == "cat":
            return cmd_cat(tr, args.path)
        if args.cmd == "pull":
            return cmd_pull(tr, args.sd_path, args.local_file)
        if args.cmd == "pull-all":
            return cmd_pull_all(tr, args.local_dir, args.ext, args.sd_dir)
        if args.cmd == "upload":
            return cmd_upload(tr, args.local_file, args.sd_path, args.reload)
        if args.cmd == "sync-recipes":
            return cmd_sync_recipes(tr, args.local_dir)
        if args.cmd == "artist":
            return cmd_artist(tr, args.name)
        if args.cmd == "run":
            print(cmd_single(tr, f"!run {args.sd_path}"))
            return 0
        if args.cmd == "reload":
            print(cmd_single(tr, "!reload"))
            return 0
        if args.cmd == "exec":
            print(cmd_single(tr, args.lua))
            return 0
        if args.cmd == "mode":
            if args.target == "off":
                print(cmd_single(tr, "cam.usb_mode('off')"))
            else:
                print(cmd_single(tr, f"!mode {args.target}"))
            return 0
        if args.cmd == "repl":
            return cmd_repl(tr)
    finally:
        tr.close()


if __name__ == "__main__":
    sys.exit(main())
