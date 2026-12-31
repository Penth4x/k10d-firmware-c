#!/usr/bin/env python3
"""End-to-end live QEMU verification of Pentax K10D MB86S02 USB 2.0 HDC:
  1. Boots custom/lvgl-lua-poc firmware under qemu-frn-usb with FRN_USB_SOCK + FRN_SD (real 4MB FAT16 SD card)
  2. Enumerates USB CDC-ACM Virtual Serial (VID 0x0A17 / PID 0x006E):
       - BUS_RESET -> GET_DESCRIPTOR(Device, Config 67B, Strings) -> SET_ADDRESS(7) -> SET_CONFIGURATION(1)
       - CDC SET_LINE_CODING (115200 8N1, 7B EP0 OUT data stage!) -> GET_LINE_CODING -> SET_CONTROL_LINE_STATE
       - Live Lua 5.4 REPL over EP2 Bulk OUT / EP1 Bulk IN:
           * `!info`
           * `=1+2*21` -> `42`
           * `=cam.model()` -> `PENTAX K10D`
           * `print("usb_ok", cam.usb_mode(), cam.usb_stats().configured)`
  3. Live runtime mode switch (`!mode msc`) -> re-enumerates as USB Mass Storage (VID 0x0A17 / PID 0x006D):
       - BUS_RESET -> GET_DESCRIPTOR(Device, Config 32B, Product String) -> SET_ADDRESS(8) -> SET_CONFIGURATION(1)
       - MSC GET_MAX_LUN (0)
       - SCSI TEST UNIT READY (0x00)
       - SCSI INQUIRY (0x12) -> "PENTAX  K10D PentH4X    1.00"
       - SCSI READ CAPACITY (10) (0x25) -> verifies real SD card sector count & 512B block size
       - SCSI READ (10) (0x28) LBA 0 -> verifies exact byte-for-byte match against SD image MBR/boot sector (0x55AA!)
       - SCSI WRITE (10) (0x2A) LBA 64 -> writes unique 512B magic pattern over USB Bulk OUT
       - SCSI READ (10) (0x28) LBA 64 -> reads back over USB Bulk IN AND verifies on-disk SD image file bytes match!
"""
import os
import pathlib
import shutil
import socket
import struct
import subprocess
import sys
import tempfile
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

QEMU = os.environ.get("K10D_QEMU", "/home/memorai/qemu-frn/build/qemu-system-frn")
FW   = os.environ.get("K10D_FW", "/home/memorai/k10d-worktrees/lvgl-lua-poc/custom-out/k10d_custom_lvgl_lua.BIN")


class UsbHost:
    def __init__(self, sock_path: str):
        self.s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        self.s.settimeout(15.0)
        for _ in range(100):
            if os.path.exists(sock_path):
                try:
                    self.s.connect(sock_path)
                    return
                except OSError:
                    pass
            time.sleep(0.05)
        raise RuntimeError(f"Could not connect to {sock_path}")

    def close(self):
        self.s.close()

    def send_msg(self, mtype: int, ep: int, payload: bytes = b""):
        hdr = struct.pack("<BBH", mtype, ep, len(payload))
        self.s.sendall(hdr + payload)

    def _recv_exact(self, n: int) -> bytes:
        buf = bytearray()
        while len(buf) < n:
            chunk = self.s.recv(n - len(buf))
            if not chunk:
                raise EOFError("USB socket closed")
            buf.extend(chunk)
        return bytes(buf)

    def recv_msg(self):
        hdr = self._recv_exact(4)
        mtype, ep, length = struct.unpack("<BBH", hdr)
        payload = self._recv_exact(length) if length else b""
        return mtype, ep, payload

    def recv_expect(self, expected_type: int):
        while True:
            t, ep, pay = self.recv_msg()
            if t == MSG_CONNECT:
                print(f"  [host] device D+ pull-up CONNECT (speed={pay[0] if pay else 0})")
                continue
            if t != expected_type:
                raise AssertionError(f"Expected msg 0x{expected_type:02x}, got 0x{t:02x} ep={ep} len={len(pay)}")
            return pay

    def bus_reset(self):
        self.send_msg(MSG_BUS_RESET, 0)

    def ctrl_in(self, bmReqType: int, bRequest: int, wValue: int, wIndex: int, wLength: int) -> bytes:
        setup = struct.pack("<BBHHH", bmReqType, bRequest, wValue, wIndex, wLength)
        self.send_msg(MSG_SETUP, 0, setup)
        out = bytearray()
        while len(out) < wLength:
            pkt = self.recv_expect(MSG_EP0_IN)
            out.extend(pkt)
            if len(pkt) < 64:
                break
        return bytes(out)

    def ctrl_out(self, bmReqType: int, bRequest: int, wValue: int, wIndex: int, data: bytes = b""):
        setup = struct.pack("<BBHHH", bmReqType, bRequest, wValue, wIndex, len(data))
        self.send_msg(MSG_SETUP, 0, setup)
        if data:
            self.send_msg(MSG_EP0_OUT, 0, data)
        zlp = self.recv_expect(MSG_EP0_IN)
        assert zlp == b"", f"Expected ZLP on ctrl_out status stage, got {len(zlp)} bytes"

    def bulk_out(self, data: bytes):
        for off in range(0, len(data), 512):
            self.send_msg(MSG_BULK_OUT, 2, data[off:off + 512])

    def bulk_in_pkt(self) -> bytes:
        return self.recv_expect(MSG_BULK_IN)

    def bulk_in_exact(self, n: int) -> bytes:
        buf = bytearray()
        while len(buf) < n:
            buf.extend(self.bulk_in_pkt())
        return bytes(buf)

    def scsi_cmd(self, tag: int, cdb: bytes, data_len: int, dir_in: bool, out_data: bytes = b""):
        flags = 0x80 if dir_in else 0x00
        cdb_pad = cdb.ljust(16, b"\x00")
        cbw = struct.pack("<4sIIBBB", b"USBC", tag, data_len, flags, 0, len(cdb)) + cdb_pad
        assert len(cbw) == 31
        self.bulk_out(cbw)
        in_data = b""
        if not dir_in and out_data:
            self.bulk_out(out_data)
        elif dir_in and data_len > 0:
            in_data = self.bulk_in_exact(data_len)
        csw = self.bulk_in_pkt()
        assert len(csw) == 13, f"Bad CSW len {len(csw)}"
        sig, rtag, residue, status = struct.unpack("<4sIIB", csw)
        assert sig == b"USBS", f"Bad CSW sig {sig!r}"
        assert rtag == tag, f"CSW tag mismatch {rtag:#x} != {tag:#x}"
        return status, residue, in_data


def make_test_sd(path: str):
    # 16 MiB real FAT16 SD image formatted by mkfs.vfat so K10D SDFS can
    # mount, list, read, and write files (!ls/!put/!cat/!run/!reload),
    # PLUS a recognizable marker at LBA 0 offset 0x100 for SCSI READ(10).
    size = 16 * 1024 * 1024
    with open(path, "wb") as f:
        f.truncate(size)
    subprocess.check_call(
        ["mkfs.vfat", "-F", "16", "-n", "PENTH4X", path],
        stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL
    )
    with open(path, "r+b") as f:
        f.seek(0x100)
        f.write(b"K10D_SD_LBA0_OK!")


def main():
    tmp = tempfile.mkdtemp(prefix="k10d_usb_e2e_")
    sock_path = os.path.join(tmp, "usb.sock")
    sd_path = os.path.join(tmp, "sd.img")
    make_test_sd(sd_path)

    env = dict(os.environ,
               FRN_USB_SOCK=sock_path,
               FRN_USB_LOG="1",
               FRN_SD=sd_path,
               FRN_COMPANION="1",
               FRN_CAP_MODEL="1")
    print(f"[e2e] qemu={QEMU}", flush=True)
    print(f"[e2e] fw={FW}", flush=True)
    qemu = subprocess.Popen(
        [QEMU, "-M", "k10d", "-display", "none", "-bios", FW],
        env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE
    )
    try:
        print("=== 1. Connecting virtual USB host to QEMU MB86S02 HDC ===")
        host = UsbHost(sock_path)
        # Wait for firmware D+ pull-up MSG_CONNECT
        t, ep, pay = host.recv_msg()
        assert t == MSG_CONNECT, f"Expected MSG_CONNECT, got 0x{t:02x}"
        print(f"  PASS: Firmware connected MB86S02 HDC (speed={'HS' if pay[0]==2 else 'FS'})")

        print("\n=== 2. Enumerating USB CDC-ACM Virtual Serial (VID=0x0A17 PID=0x006E) ===")
        host.bus_reset()
        dev = host.ctrl_in(0x80, 0x06, 0x0100, 0, 18)
        vid, pid = struct.unpack_from("<HH", dev, 8)
        assert (vid, pid) == (0x0A17, 0x006E), f"Bad CDC VID/PID {vid:#x}/{pid:#x}"
        cfg = host.ctrl_in(0x80, 0x06, 0x0200, 0, 67)
        assert len(cfg) == 67 and cfg[1] == 0x02
        # Wave 2 U1b: verify OTHER_SPEED_CONFIGURATION (0x07) returns opposite-speed Bulk MPS=64
        osc = host.ctrl_in(0x80, 0x06, 0x0700, 0, 67)
        assert len(osc) == 67 and osc[1] == 0x07, f"Bad OTHER_SPEED_CONFIGURATION: len={len(osc)} type={osc[1]:#x}"
        ep1_mps = struct.unpack_from("<H", osc, 67 - 14 + 4)[0]
        ep2_mps = struct.unpack_from("<H", osc, 67 - 7 + 4)[0]
        assert (ep1_mps, ep2_mps) == (64, 64), f"Expected FS MPS (64,64) in OTHER_SPEED_CONFIG, got ({ep1_mps},{ep2_mps})"
        prod = host.ctrl_in(0x80, 0x06, 0x0302, 0x0409, 64)[2:].decode("utf-16le")
        host.ctrl_out(0x00, 0x05, 7, 0)       # SET_ADDRESS(7)
        host.ctrl_out(0x00, 0x09, 1, 0)       # SET_CONFIGURATION(1)
        # CDC SET_LINE_CODING (115200 8N1) + GET_LINE_CODING + SET_CONTROL_LINE_STATE
        lc = struct.pack("<IBBB", 115200, 0, 0, 8)
        host.ctrl_out(0x21, 0x20, 0, 0, lc)
        lc_rd = host.ctrl_in(0xA1, 0x21, 0, 0, 7)
        assert lc_rd == lc, f"Line coding mismatch: {lc_rd!r} != {lc!r}"
        host.ctrl_out(0x21, 0x22, 0x0003, 0)  # DTR+RTS
        print(f"  PASS: Enumerated CDC-ACM VID={vid:#06x} PID={pid:#06x} Product={prod!r} (115200 8N1)")

        print("\n=== 3. Testing Independent USB Task (!help / !info / !diag) & Live Lua 5.4 REPL ===")
        # Slice #9 decoupling proof: !help, !info, and lock-free !diag are served directly by the
        # dedicated USB REALOS task (prio 19) even BEFORE the GUI task finishes booting!
        host.bulk_out(b"!help\n")
        pkt = host.bulk_in_pkt()
        help_buf = bytearray(pkt)
        while len(pkt) == 512:
            pkt = host.bulk_in_pkt()
            help_buf.extend(pkt)
        help_resp = help_buf.decode("utf-8", errors="replace").strip()
        print(f"  CDC> !help  =>  {help_resp.splitlines()[0]}")
        assert "K10D PentH4X USB CDC-ACM Commands" in help_resp

        host.bulk_out(b"!info\n")
        early_info = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
        print(f"  CDC> !info (early)  =>  {early_info}")
        assert "usb_tid=" in early_info and "ui_tid=" in early_info and "ui_stage=" in early_info

        if "ui_stage=running" not in early_info:
            # Verify fast non-blocking UI-not-ready response while UI is still initializing
            host.bulk_out(b"=1+1\n")
            nr_resp = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
            print(f"  CDC> =1+1 (pre-UI)  =>  {nr_resp}")
            assert "ERR: UI not ready (stage=" in nr_resp, f"Expected fast UI-not-ready guard, got {nr_resp!r}"

            # Verify lock-free !diag works even before UI finishes booting
            host.bulk_out(b"!diag\n")
            pkt = host.bulk_in_pkt()
            early_diag = pkt.decode("utf-8", errors="replace")
            while "=== END DIAG ===" not in early_diag or len(pkt) == 512:
                pkt = host.bulk_in_pkt()
                early_diag += pkt.decode("utf-8", errors="replace")
                if "=== END DIAG ===" in early_diag and len(pkt) < 512:
                    break
            print(f"  CDC> !diag (pre-UI)  =>  {len(early_diag)} B ({early_diag.splitlines()[1]})")
            assert "=== PENTAX K10D PentH4X LOCK-FREE DIAG ===" in early_diag and "USB_TID=" in early_diag

            # Deterministically wait for the independent UI task to reach ui_stage=running
            t_wait = time.monotonic()
            while time.monotonic() - t_wait < 45.0:
                time.sleep(0.5)
                host.bulk_out(b"!info\n")
                cur_info = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
                if "ui_stage=running" in cur_info:
                    print(f"  CDC> !info (ready in {time.monotonic()-t_wait:.1f}s)  =>  {cur_info}")
                    break
            else:
                raise AssertionError(f"UI task did not reach running stage; last !info: {cur_info!r}")

        for cmd, expect in [
            ("!mem\n", "RTOS="),
            ("=1+2*21\n", "43"),
            ("=cam.model()\n", "PENTAX K10D"),
            ('print("REPL_OK", cam.usb_mode(), cam.usb_stats().configured)\n', "REPL_OK\tcdc\ttrue"),
            ('local a=tonumber("-0.7"); local b=tonumber("2.8"); local c=tonumber("-1.0"); print("FLOAT_OK", math.floor(a*3+0.5), math.floor(b*10+0.5), math.floor(c*3+0.5), a<0, b>2.5, (a+b)>2.0)\n', "FLOAT_OK\t-2\t28\t-3\ttrue\ttrue\ttrue"),
            ('local m=cam.mem_info(); print("MEM_OK", m.lua_kb>0, m.heap_cur>0, m.sys_heap_bytes==4194304, m.rtos_pools==7, m.rtos_total_bytes>0)\n', "MEM_OK\ttrue\ttrue\ttrue\ttrue\ttrue"),
            ('print("CAL_OK", cam.calendar_days_in_month(2024,2), cam.calendar_days_in_month(2025,2), cam.calendar_is_leap(2000), cam.calendar_is_leap(1900))\n', "CAL_OK\t29\t28\ttrue\tfalse"),
            ('print("EV_OK", cam.ev_code_to_tenths(0x10), cam.ev_code_to_tenths(0xf0), cam.ev_code_to_tenths(0x00), cam.ev_index_to_code(0))\n', "EV_OK\t-20\t20\t0\t240"),
            ('local ok,ts=cam.rtc_set(2026,2,31,14,35,50); local rt=cam.rtc_table(); print("RTC_OK", ok, ts, rt.year, rt.month, rt.day, rt.hw_status, rt.hw_writes>=1, rt.init_magic_08)\n', "RTC_OK\ttrue\t2026-02-28 14:35:50\t2026\t2\t28\thw_ok\ttrue\ttrue"),
            ('cam.setting_set(0x96,0); cam.setting_set(0xa5,62); cam.setting_set(0xa6,27); cam.setting_set(0xa7,0); cam.setting_set(0xa8,0); cam.rtc_set(2026,12,23,22,30,0); local kt=cam.rtc_time_for_city(27,false); local ci=cam.world_city_info(27); local sok=cam.rtc_hw_sync(); print("WORLD_OK", ci.name, ci.utc_sec, kt.year, kt.month, kt.day, kt.hour, kt.minute, sok)\n', "WORLD_OK\tKathmandu\t20700\t2026\t12\t24\t9\t15\ttrue"),
            ('local ih=cam.input_health(); local cs=ih.stub_callers or {}; local ok=true; for i=1,3 do local c=cs[i] or 0; if c<0x10008098 or c>=0x100080f4 then ok=false end end; print("STUB_OK", ih.stub_hits, ok)\n', "STUB_OK\t3\ttrue"),
            ('local sw=cam.switch_state(); local ok,b=cam.backup_per_unit(); local dk=cam.dust_removal(); print("SLICE3_OK", type(sw.raw)=="string", #sw.raw==26, sw.mpin~=nil, ok, b and b.total_bytes or 0, b and b.verified, b and b.crc_pu1~=0 and b.crc_cal1~=0, type(dk)=="boolean", cam.input_health().stub_hits)\n', "SLICE3_OK\ttrue\ttrue\ttrue\ttrue\t212992\ttrue\ttrue\ttrue\t3"),
            ('local c=0; local oc=ui.clear; ui.clear=function() c=c+1; return oc() end; ui_goto("world_time"); c=0; on_input({down=true}); on_input({right=true}); ui.clear=oc; print("SLICE4_UI", c)\n', "SLICE4_UI\t0"),
            ('local osd=cam.sd_info; cam.sd_info=function() return {mounted=false} end; local ok,_,_,_,_,e=capture_single_frame(0); cam.sd_info=osd; print("SLICE4_SD_NEG", ok, e)\n', "SLICE4_SD_NEG\tfalse\tNo SD card inserted"),
            ('local af=cam.af_info(); local ln=cam.lens_info(); local sb=cam.strobe_info(); local sr=cam.sr_info(); local sd=cam.sd_info(); print("HW_OK", af.pint_um~=nil, af.pint_shift_um~=nil, #ln.fields, #sb.fields, #sr.fields, sd.mounted, sd.total_kb>0, sd.label)\n', "HW_OK\ttrue\ttrue\t12\t12\t10\ttrue\ttrue\tPENTH4X"),
            ('local sf=cam.safox_read(1); local c=0; local oc=ui.clear; ui_goto("fn"); on_input({down=true}); on_input({right=true}); on_input({ok=true}); ui.clear=function() c=c+1; return oc() end; on_input({down=true}); on_input({ok=true}); ui.clear=oc; ui_goto("info"); print("SAFOX_OK", sf.ok, sf.name, #sf.a, #sf.b, sf.low_light, c)\n', "SAFOX_OK\ttrue\tP0 Center-H\t48\t48\tfalse\t0"),
            ('cam.setting_set(0x52, 2); local sv=cam.settings_save(); local sy=cam.sync_companion(); print("CFG_OK", cam.setting_get(0x52), sv, sy)\n', "CFG_OK\t2\ttrue\ttrue"),
            ('local ok,p,sz,w,h=cam.capture_jpeg({iso=400,exp_num=1,exp_den=500,fnum_x10=28,focal_mm=58,desc="E2E_TEST"}); local ex=cam.jpeg_exif(p); local dok,dsz,dh,dex=cam.load_jpeg_layer_a(p); print("CAP_OK", ok, p, sz>1000, w, h, ex.model, ex.iso, dok, #cam.list_dcim()>=1)\n', "CAP_OK\ttrue\tC:\\DCIM\\100PENTX\\IMGP0001.JPG\ttrue\t1824\t1216\tPENTAX K10D\t400\ttrue\ttrue"),
            ('local o1=cam.prime_deint(); local o2=cam.prime_b2y({wb=1,ba=2,gm=-1}); local o3,rl=cam.prime_jpeg_encode({w=1824,h=1216,quality=1}); local o4,p2,sz2=cam.prime_write_dcim_jpeg(rl,{iso=200,desc="LUA_ORCH"}); local lk=cam.set_file_protect(p2,true); local d1=cam.delete_file(p2); cam.set_file_protect(p2,false); local d2=cam.delete_file(p2); print("ORCH_OK", o1, o2, o3, o4, sz2>1000, lk, d1, d2)\n', "ORCH_OK\ttrue\ttrue\ttrue\ttrue\ttrue\ttrue\tfalse\ttrue"),
            ('local ms=cam.uptime_ms(); print("UP_OK", ms>=0)\n', "UP_OK\ttrue"),
            ('local ok,n=cam.dump_diag("C:\\\\DIAG.TXT"); local s=cam.read_sd_file("C:\\\\DIAG.TXT") or ""; local del=cam.delete_file("C:\\\\DIAG.TXT"); print("SLICE8_DIAG", ok, n>400, s:find("F_USB20HDC")~=nil, s:find("GPIO107")~=nil, s:find("SDHCI")~=nil, s:find("VER=")==nil, s:find("FR30_ICR")~=nil, s:find("STUB_HITS=3")~=nil, del)\n', "SLICE8_DIAG\ttrue\ttrue\ttrue\ttrue\ttrue\ttrue\ttrue\ttrue\ttrue"),
            ('local a,b,c=cam.mmio_read32,cam.mmio_read16,cam.mmio_read8; local deny=(a(0x680001c0)==nil and a(0x680000f0)==nil and a(0x67000020)==nil and a(0x50000100)==nil and a(0x440)==nil and a(0x30000000)==nil); print("SLICE12_MMIO", a(0x68000000)~=nil, b(0x40100402)~=nil, b(0x67000030)~=nil, c(0x50000107)~=nil, c(0x460)~=nil, deny)\n', "SLICE12_MMIO\ttrue\ttrue\ttrue\ttrue\ttrue\ttrue"),
            ('local st=cam.usb_stats(); print("SLICE9_TASKS", st.usb_tid>0, st.ui_tid>0, st.usb_tid~=st.ui_tid, st.ui_stage, cam.input_health().ctx_violations)\n', "SLICE9_TASKS\ttrue\ttrue\ttrue\trunning\t0"),
        ]:
            host.bulk_out(cmd.encode())
            resp = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
            print(f"  CDC> {cmd.strip()}  =>  {resp.splitlines()[0]}")
            assert expect in resp, f"Expected {expect!r} in {resp!r}"

        # Wave 2 U1c: exact 512-byte CDC reply MUST be terminated by a trailing ZLP (0-byte packet)
        host.bulk_out(b'=string.rep("A",510)\n')
        p512 = host.bulk_in_pkt()
        zlp = host.bulk_in_pkt()
        assert len(p512) == 512 and p512 == b"A" * 510 + b"\r\n", f"Bad 512B CDC pkt: len={len(p512)}"
        assert len(zlp) == 0, f"Expected trailing ZLP after 512B CDC pkt, got {len(zlp)} B"
        print("  PASS: Exact-512B CDC Bulk IN trailing ZLP verified!")

        # Slice #9: Zero-Lua lock-free !diag served directly by the independent USB REALOS task
        host.bulk_out(b"!diag\n")
        pkt = host.bulk_in_pkt()
        diag_out = pkt.decode("utf-8", errors="replace")
        while "=== END DIAG ===" not in diag_out or len(pkt) == 512:
            pkt = host.bulk_in_pkt()
            diag_out += pkt.decode("utf-8", errors="replace")
            if "=== END DIAG ===" in diag_out and len(pkt) < 512:
                break
        print(f"  CDC> !diag  =>  {len(diag_out)} B ({diag_out.splitlines()[1]})")
        for needle in ["=== PENTAX K10D PentH4X LOCK-FREE DIAG ===", "USB_TID=", "UI_TID=", "STAGE=running", "STUB_HITS=3", "F_USB20HDC", "SDHCI", "FR30_ICR"]:
            assert needle in diag_out, f"Missing {needle!r} in !diag output: {diag_out!r}"
        print("  PASS: Live Lua 5.4 REPL + decoupled USB task (!info / !diag / SLICE9_TASKS) verified!")

        print("\n=== 3b. Testing Live SD File Transfer (!put / !ls / !cat / !run / !reload) over USB CDC ===")
        lua_payload = b'HELLO_FROM_USB_UPLOAD = "PENTH4X_LIVE_SD_OK"\n'
        host.bulk_out(f"!put C:\\HELLO.LUA {len(lua_payload)}\n".encode())
        rdy = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
        print(f"  CDC> !put C:\\HELLO.LUA {len(lua_payload)}  =>  {rdy}")
        assert rdy == f"READY {len(lua_payload)}", f"Bad READY: {rdy!r}"
        host.bulk_out(lua_payload)
        wrote = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
        print(f"  CDC> [raw {len(lua_payload)}B]  =>  {wrote}")
        assert wrote.startswith("OK: wrote "), f"Upload failed: {wrote!r}"

        host.bulk_out(b"!ls C:\\\n")
        ls_out = host.bulk_in_pkt().decode("utf-8", errors="replace")
        while "END\r\n" not in ls_out:
            ls_out += host.bulk_in_pkt().decode("utf-8", errors="replace")
        print(f"  CDC> !ls C:\\  =>  {ls_out.strip().replace(chr(13)+chr(10), ' | ')}")
        assert "HELLO.LUA" in ls_out.upper(), f"HELLO.LUA missing in !ls: {ls_out!r}"

        host.bulk_out(b"!cat C:\\HELLO.LUA\n")
        cat_raw = host.bulk_in_pkt()
        while b"\r\nEND\r\n" not in cat_raw:
            cat_raw += host.bulk_in_pkt()
        assert f"OK {len(lua_payload)}\r\n".encode() in cat_raw
        assert lua_payload in cat_raw, f"Readback mismatch: {cat_raw!r}"
        print("  PASS: !put + !ls + !cat verified byte-for-byte on live K10D SDFS!")

        host.bulk_out(b"!run C:\\HELLO.LUA\n")
        run_out = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
        print(f"  CDC> !run C:\\HELLO.LUA  =>  {run_out}")
        assert run_out.startswith("OK: ran "), f"!run failed: {run_out!r}"

        host.bulk_out(b"=HELLO_FROM_USB_UPLOAD\n")
        val_out = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
        print(f"  CDC> =HELLO_FROM_USB_UPLOAD  =>  {val_out}")
        assert val_out == "PENTH4X_LIVE_SD_OK", f"Unexpected Lua global: {val_out!r}"

        # Slice #6: Corrupt JPEG (>= 64B, valid SOI+SOF0, corrupt scan) hits HW 0x40030000 decode
        # error (0x4003000f:0x20) and must abort fast (< 200ms) instead of timing out 600ms!
        bad_jpg = (
            b"\xff\xd8"                                         # SOI
            b"\xff\xc0\x00\x11\x08\x00\x40\x00\x40\x03"         # SOF0 64x64, 3 comps
            b"\x01\x21\x00\x02\x11\x01\x03\x11\x01"             # 4:2:2 sampling
            b"\xff\xda\x00\x0c\x03\x01\x00\x02\x11\x03\x11\x00\x3f\x00"  # SOS
            + bytes([0xaa, 0x55] * 48)                          # corrupt entropy bytes (total 131B)
        )
        host.bulk_out(f"!put C:\\BAD.JPG {len(bad_jpg)}\n".encode())
        rdy2 = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
        assert rdy2 == f"READY {len(bad_jpg)}", f"Bad READY for BAD.JPG: {rdy2!r}"
        host.bulk_out(bad_jpg)
        wrote2 = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
        assert wrote2.startswith("OK: wrote "), f"Upload BAD.JPG failed: {wrote2!r}"
        host.bulk_out(b'local t0=cam.uptime_ms(); local ok,_,_,_,err=cam.load_jpeg_layer_a("C:\\\\BAD.JPG"); local dt=cam.uptime_ms()-t0; local del=cam.delete_file("C:\\\\BAD.JPG"); print("SLICE6_BADJPG", ok, dt<200, del, dt, err)\n')
        bad_resp = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
        print(f"  CDC> SLICE6_BADJPG  =>  {bad_resp.splitlines()[0]}")
        assert "SLICE6_BADJPG\tfalse\ttrue\ttrue" in bad_resp and "JPEG decode inactive" in bad_resp, f"Corrupt JPEG did not hit HW error abort: {bad_resp!r}"

        host.bulk_out(b"!reload\n")
        rel_out = host.bulk_in_pkt().decode("utf-8", errors="replace").strip()
        print(f"  CDC> !reload  =>  {rel_out}")
        assert rel_out.startswith("OK: reloaded "), f"!reload failed: {rel_out!r}"
        print("  PASS: Live SD Lua script upload, execution & UI hot-reload verified!")

        print("\n=== 4. Live Mode Switch (!mode msc) & USB Mass Storage Enumeration (VID=0x0A17 PID=0x006D) ===")
        host.bulk_out(b"!mode msc\n")
        resp = host.bulk_in_pkt().decode().strip()
        print(f"  CDC> !mode msc  =>  {resp}")
        assert "MSC" in resp
        time.sleep(0.15)
        host.bus_reset()
        dev2 = host.ctrl_in(0x80, 0x06, 0x0100, 0, 18)
        vid2, pid2 = struct.unpack_from("<HH", dev2, 8)
        assert (vid2, pid2) == (0x0A17, 0x006D), f"Bad MSC VID/PID {vid2:#x}/{pid2:#x}"
        cfg2 = host.ctrl_in(0x80, 0x06, 0x0200, 0, 32)
        assert len(cfg2) == 32 and cfg2[14] == 0x08 and cfg2[15] == 0x06 and cfg2[16] == 0x50
        prod2 = host.ctrl_in(0x80, 0x06, 0x0302, 0x0409, 64)[2:].decode("utf-16le")
        host.ctrl_out(0x00, 0x05, 8, 0)
        host.ctrl_out(0x00, 0x09, 1, 0)
        max_lun = host.ctrl_in(0xA1, 0xFE, 0, 0, 1)
        assert max_lun == b"\x00"
        print(f"  PASS: Enumerated USB MSC BOT VID={vid2:#06x} PID={pid2:#06x} Product={prod2!r} MaxLUN=0")

        print("\n=== 5. Testing SCSI BOT Transactions Against Live K10D SD Card ===")
        st, _, inq = host.scsi_cmd(1, struct.pack(">BBBBBB", 0x12, 0, 0, 0, 36, 0), 36, True)
        assert st == 0 and b"PENTAX" in inq and b"PentH4X" in inq
        print(f"  SCSI INQUIRY: {inq[8:36].decode('ascii')!r}")

        st, _, _ = host.scsi_cmd(2, b"\x00" * 6, 0, True)
        print(f"  SCSI TEST UNIT READY: status={st}")

        st, _, cap = host.scsi_cmd(3, b"\x25" + b"\x00" * 9, 8, True)
        last_lba, blk_sz = struct.unpack(">II", cap)
        print(f"  SCSI READ CAPACITY(10): status={st} sectors={last_lba+1} block_size={blk_sz}")
        assert st == 0 and blk_sz == 512 and last_lba + 1 >= 8000

        # READ(10) LBA 0 -> verify MBR boot signature & marker (10-byte CDB: op, flags, lba[4], grp, len[2], ctrl)
        st, _, sec0 = host.scsi_cmd(4, struct.pack(">BBIBHB", 0x28, 0, 0, 0, 1, 0), 512, True)
        assert st == 0 and sec0[510:512] == b"\x55\xAA" and sec0[0x100:0x110] == b"K10D_SD_LBA0_OK!"
        print("  PASS: SCSI READ(10) LBA 0 matched SD card MBR & marker byte-for-byte!")

        # WRITE(10) LBA 1024 -> write unique 512B pattern over USB MSC (well past FAT16 tables), verify READ(10) AND host SD image!
        pattern = (b"PENTH4X_USB_MSC_WRITE10_VERIFIED!" * 16)[:512]
        st, _, _ = host.scsi_cmd(5, struct.pack(">BBIBHB", 0x2A, 0, 1024, 0, 1, 0), 512, False, pattern)
        assert st == 0, f"SCSI WRITE(10) failed status={st}"
        st, _, rd1024 = host.scsi_cmd(6, struct.pack(">BBIBHB", 0x28, 0, 1024, 0, 1, 0), 512, True)
        assert st == 0 and rd1024 == pattern, "SCSI READ(10) readback mismatch!"
        disk_sec1024 = pathlib.Path(sd_path).read_bytes()[1024 * 512:1025 * 512]
        assert disk_sec1024 == pattern, "Host SD image on disk did not receive USB WRITE(10)!"
        print("  PASS: SCSI WRITE(10) + READ(10) LBA 1024 verified byte-for-byte on BOTH USB & SD image!")

        host.close()
        print("\n=== ALL USB CDC-ACM + USB MSC END-TO-END TESTS PASSED 100%! ===")
        return 0
    finally:
        qemu.terminate()
        try:
            _, err = qemu.communicate(timeout=3)
            for ln in err.decode("utf-8", errors="replace").splitlines():
                if "[usb]" in ln or "[sd]" in ln:
                    print("  QEMU:", ln)
        except Exception:
            qemu.kill()
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
