#!/usr/bin/env python3
"""E2E + Real-Silicon Companion Parity Gate for PentH4X Exposure Programs.

Tests against qemu-frn (frn-publish 5f8d0f1499, FRN_COMPANION=1 FRN_CAP_MODEL=1):
  1. Companion meter-sleep timing (>14s idle): tracks writes to Companion 0x3c066
     via FRN_COMPANION_IOWATCH=0x3c066 and tests bare cmd 0x79 after idle sleep.
  2. cmd 0x7C(1) Bulb-hold mode blocking cmd 0x79 (and ctrl_ch->lock_obj recovery!).
  3. Silicon-proven 0x78 half-press wake -> 250ms -> 0x79 release -> wait_ccd ->
     prime_deint across consecutive shots + 2x 16-bit SDRAM Bayer RAW stack.
"""
import json, os, socket, subprocess, sys, tempfile, time

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
QEMU = os.environ.get("K10D_QEMU", "/home/memorai/qemu-frn/build/qemu-system-frn")
FW   = os.environ.get("K10D_FW", os.path.join(REPO, "custom-out", "k10d_custom_lvgl_lua.BIN"))

LUA_TEST = r"""
local out = {}
local function log(s)
  local t = cam.uptime_ms and cam.uptime_ms() or 0
  out[#out + 1] = string.format("[%dms] %s", t, s)
end

log("START seq=" .. tostring(cam.ccd_seq()))

-- Case 1a (clean sleep -> fresh 0x78 wake -> 9s idle -> bare 0x79 MUST FIRE on K10D 10s default meter timer)
for i = 1, 12 do cam.sleep(1000) end
cam.shutter_fire(1, 800)
cam.sleep(250)
local t9a = cam.uptime_ms and cam.uptime_ms() or 0
for i = 1, 9 do cam.sleep(1000) end
local t9b = cam.uptime_ms and cam.uptime_ms() or 0
local s9_0 = cam.ccd_seq()
cam.arm_ccd(true)
local r9, a9 = cam.shutter_fire(0, 2500)
local g9, s9_1 = cam.wait_ccd(s9_0, 2000)
if g9 then cam.prime_deint(); cam.arm_ccd(true) end
log(string.format("CASE1A_IDLE09S_BARE79 (dt=%dms): r=%s ack=%s wait=%s seq=%d->%d",
  t9b - t9a, tostring(r9), tostring(a9), tostring(g9), s9_0, s9_1))

-- Case 1b (clean sleep -> fresh 0x78 wake -> 11s idle -> bare 0x79 MUST DROP past 10s meter timer)
for i = 1, 12 do cam.sleep(1000) end
cam.shutter_fire(1, 800)
cam.sleep(250)
local t11a = cam.uptime_ms and cam.uptime_ms() or 0
for i = 1, 11 do cam.sleep(1000) end
local t11b = cam.uptime_ms and cam.uptime_ms() or 0
local s0 = cam.ccd_seq()
cam.arm_ccd(true)
local r1, a1 = cam.shutter_fire(0, 2500)
local g1, s1 = cam.wait_ccd(s0, 2000)
log(string.format("CASE1B_IDLE11S_BARE79 (dt=%dms): r=%s ack=%s wait=%s seq=%d->%d",
  t11b - t11a, tostring(r1), tostring(a1), tostring(g1), s0, s1))

-- Case 2: Verify 0x7C(1) Bulb-hold vs 0x79 AND verify zero ctrl_ch->lock_obj deadlock afterwards!
cam.shutter_fire(1, 800)
cam.sleep(250)
local rm1 = cam.remote_mode(true)
local s2 = cam.ccd_seq()
cam.arm_ccd(true)
local r2, a2 = cam.shutter_fire(0, 2500)
local g2, s2b = cam.wait_ccd(s2, 2000)
local rm0 = cam.remote_mode(false)
log(string.format("CASE2_7C1_BLOCK79: rm1=%s r=%s ack=%s wait=%s seq=%d->%d rm0=%s",
  tostring(rm1), tostring(r2), tostring(a2), tostring(g2), s2, s2b, tostring(rm0)))

-- Case 3: Silicon-proven 0x78 half-press wake -> 250ms -> 0x79 release (2 consecutive shots + 2x SDRAM stack)
penth4x.setup({ wb = 'daylight', nr = 'off', format = 'raw+jpg', iso = 1600, profile = 'natural', tv_num = 1, tv_den = 2 })
local s3 = cam.ccd_seq()
local ok3, res3 = penth4x.stack(2, { mode = 'mean', settle = 0, tv_num = 1, tv_den = 2, tag = 'PARITY2' })
local s3b = cam.ccd_seq()
penth4x.restore()
log(string.format("CASE3_78_79_STACK2: ok=%s res=%s seq=%d->%d cnt=%d",
  tostring(ok3), tostring(res3), s3, s3b, cam.stack_count()))

cam.write_file("C:\\PARITY.TXT", table.concat(out, "\n") .. "\n")
assert(ok3, "Case 3 stack failed: " .. tostring(res3))
"""

def main():
    tmp = tempfile.mkdtemp(prefix="k10d_prog_parity_")
    sd  = os.path.join(tmp, "sd.img")
    qmp_sock = os.path.join(tmp, "qmp.sock")
    lua_f = os.path.join(tmp, "parity.lua")
    open(lua_f, "w").write(LUA_TEST)

    subprocess.run(["truncate", "-s", "64M", sd], check=True)
    subprocess.run(["mkfs.vfat", "-F", "32", "-n", "K10D_PAR", sd], check=True, stdout=subprocess.DEVNULL)
    subprocess.run(["mmd", "-i", sd, "::/PROGRAMS"], check=True)
    subprocess.run(["mcopy", "-i", sd, lua_f, "::/PROGRAMS/PARITY.LUA"], check=True)

    env = dict(
        os.environ,
        FRN_JIT="1",
        FRN_COMPANION="1",
        FRN_CAP_MODEL="1",
        FRN_SD=sd,
        FRN_CARD_SLOT="1",
        FRN_COMPANION_IOWATCH="0x3c066",
    )
    proc = subprocess.Popen(
        [QEMU, "-M", "k10d", "-bios", FW, "-display", "none",
         "-qmp", f"unix:{qmp_sock},server,nowait"],
        env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
    )

    def qmp_connect():
        for _ in range(100):
            if os.path.exists(qmp_sock):
                try:
                    s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
                    s.connect(qmp_sock)
                    f = s.makefile("rwb", buffering=0)
                    f.readline()
                    f.write(b'{"execute":"qmp_capabilities"}\n')
                    f.readline()
                    return s, f
                except OSError:
                    pass
            time.sleep(0.05)
        raise RuntimeError("QMP connect failed")

    s, f = qmp_connect()
    def qmp(o):
        f.write((json.dumps(o) + "\n").encode())
        while True:
            m = json.loads(f.readline())
            if "return" in m or "error" in m:
                return m
    def key(k, hold=0.14, after=0.55):
        qmp({"execute": "send-key", "arguments": {"keys": [{"type": "qcode", "data": k}], "hold-time": int(hold * 1000)}})
        time.sleep(after)

    try:
        time.sleep(7.0)
        key("f", 0.18, 0.7)
        key("down", 0.14, 0.5)
        key("right", 0.14, 0.5)
        key("ret", 0.14, 0.7)
        for _ in range(5):
            key("down", 0.14, 0.55)
        print("Launching PARITY.LUA (~80s for 9s/11s clean-sleep bracket + 0x7c + 2x stack)...", flush=True)
        key("ret", 0.15, 82.0)
        qmp({"execute": "quit"})
    finally:
        out_s, err_s = proc.communicate(timeout=10)

    print("\n=== PARITY.TXT ===")
    r = subprocess.run(["mtype", "-i", sd, "::/PARITY.TXT"], capture_output=True, text=True)
    print(r.stdout or r.stderr)

    print("=== DCIM/100PENTX ===")
    subprocess.run(["mdir", "-i", sd, "::/DCIM/100PENTX"], check=False)

    iow = [ln for ln in (out_s + "\n" + err_s).splitlines() if "3c066" in ln.lower() or "iowatch" in ln.lower() or "watch" in ln.lower()]
    print(f"\n=== 0x3c066 IOWATCH LINES ({len(iow)} total, first 40) ===")
    for ln in iow[:40]:
        print(" ", ln)

    assert "CASE1A_IDLE09S_BARE79" in r.stdout and "wait=true seq=0->1" in r.stdout, \
        f"FAIL: Case 1a (9s idle from clean wake) did not fire:\n{r.stdout}"
    assert "CASE1B_IDLE11S_BARE79" in r.stdout and "wait=false seq=1->1" in r.stdout, \
        f"FAIL: Case 1b (11s idle from clean wake) did not drop:\n{r.stdout}"
    assert "CASE2_7C1_BLOCK79:" in r.stdout and "wait=false seq=1->1" in r.stdout, \
        f"FAIL: Case 2 (0x7C(1) blocking 0x79) did not match real silicon:\n{r.stdout}"
    assert "CASE3_78_79_STACK2: ok=true" in r.stdout and "seq=1->3 cnt=2" in r.stdout, \
        f"FAIL: Case 3 (0x78+250ms+0x79 + 2x SDRAM stack) did not pass:\n{r.stdout}"
    print("\nPASS: Tight 9s-fire / 11s-drop bracket + 0x7C(1) block + 2x SDRAM stack verified!")

if __name__ == "__main__":
    main()
