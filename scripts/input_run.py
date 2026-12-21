#!/usr/bin/env python3
"""input_run.py — run a K10D image with a state-triggered input script, screenshot at each pause.

Inputs and screenshots happen at FIRMWARE STATES, never at a wall-clock time or a fixed instruction
count (the recompiled firmware executes more instructions than stock to reach the same point).
The emulator does the triggering (FRN_INPUT, see target/frn/op_helper.c); this script only answers
each `pause` step with a screendump and `cont`.

  input_run.py BIOS OUTPREFIX SCRIPT [--trace FILE.etr] [--map LINK.map] [--qemu PATH] [--timeout SECS]

SCRIPT = <trigger>:<action>;...  run in order (full reference: FRN_INPUT in target/frn/op_helper.c)
  triggers  fn=NAME[*K]   the K-th call of function NAME (resolved for this image: stock through
                          the @k10d source headers, a recompiled image through --map, default
                          cpu/out/firmware.map)
            pc=0xADDR[*K] the same by address
            idle=N        no RTOS task switch for N instructions (settled)
            insns=N       N instructions after the previous step (hold times)
  actions   key=NAME (press+release)  down=NAME  up=NAME  pause (screenshot)  mark  exit
  deadline  each trigger must happen within FRN_INPUT_TIMEOUT (default 1e9) instructions of the
            previous step, or ~N on the trigger (fn=x~200000000:pause); a miss FAILS the run.
Prints RESULT: PASS / FAIL; exit status 0 / 1.

Writes OUTPREFIX_<k>.png for the k-th pause and OUTPREFIX.log (the emulator's [input] lines).
Example — on the language screen, hold Down for 30M instructions, release, wait for settle, shoot:
  fn=get_language_select_screen:mark;idle=20000000:pause;idle=20000000:down=down;insns=30000000:up=down;idle=20000000:pause
"""
import glob, json, os, re, socket, subprocess, sys, time
sys.stdout.reconfigure(line_buffering=True)     # progress shows in a log file as it happens
sys.stderr.reconfigure(line_buffering=True)
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
STOCK = '/home/memorai/k10d-re/FWDC162B.BIN'

COMPANION_PART = (0x800000, 0x840000)   # the companion CPU's flash in the image (companion_image.py)

def stock_main_firmware(bios):
    """everything outside the companion partition is byte-identical to stock: the stock image, or a
    recompiled-companion candidate (stock main firmware), whose fn= names are stock addresses"""
    a, b = open(bios, 'rb').read(), open(STOCK, 'rb').read()
    lo, hi = COMPANION_PART
    return len(a) == len(b) and a[:lo] == b[:lo] and a[hi:] == b[hi:]

def resolve_names(script, bios, mp):
    """fn=NAME[*K] -> pc=0xADDR[*K] for THIS image: the original firmware resolves through the
    `@k10d NAME @ 0x<va>` source headers, a recompiled image through its link map (--map)."""
    names = set(re.findall(r'\bfn=(\w+)', script))
    if not names: return script
    stock = stock_main_firmware(bios)
    addr = {}
    if stock:
        import k10d_headers
        for fn in k10d_headers.all_c_functions():
            if fn.c_name in names:
                addr.setdefault(fn.c_name, fn.orig_va)
            if fn.orig_name in names:
                addr.setdefault(fn.orig_name, fn.orig_va)
        for n, va, _ in k10d_headers.all_entries(c=False, asm=True):
            if n in names:
                addr.setdefault(n, va)
    else:
        txt = open(mp, encoding='latin-1').read()
        for n in names:
            # '@' marks a symbol at the start of its section (every function, when each has its own section)
            m = re.search(r'^\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+@?_%s\s*$' % re.escape(n), txt, re.M)
            if m: addr[n] = int(m.group(1), 16)
    missing = names - set(addr)
    if missing: sys.exit('cannot resolve %s in %s' % (sorted(missing), 'stock headers' if stock else mp))
    return re.sub(r'\bfn=(\w+)', lambda m: 'pc=0x%x' % addr[m.group(1)], script)

def main():
    a = sys.argv[1:]
    def opt(name, default=None):
        if name in a:
            i = a.index(name); v = a[i + 1]; del a[i:i + 2]; return v
        return default
    trace = opt('--trace'); qemu = opt('--qemu', '/home/memorai/qemu-frn/build/qemu-system-frn')
    tmo = float(opt('--timeout', '900'))
    bios, out, script = a[0], a[1], a[2]
    mp = opt('--map', None)
    if mp is None:
        # the map must be the image's own: a copied image (X.BIN) brings X.map; only the tree's own image may
        # use the tree's map. Defaulting a copy to cpu/out/firmware.map resolves fn= steps to another build's
        # addresses and the run waits forever for a pc that never comes (it looked like a boot regression).
        side = os.path.splitext(bios)[0] + '.map'
        tree_img = os.path.join(ROOT, 'cpu', 'out', 'candidate_FWDC162B.BIN')
        if os.path.exists(side): mp = side
        elif os.path.abspath(bios) == tree_img: mp = os.path.join(ROOT, 'cpu', 'out', 'firmware.map')
        else: mp = ''
    if not mp and re.search(r'\bfn=', script) and not stock_main_firmware(bios):
        sys.exit('%s: fn= steps need this image\'s link map: pass --map, or put %s beside it'
                 % (bios, os.path.splitext(os.path.basename(bios))[0] + '.map'))
    script = resolve_names(script, bios, mp)
    print('script:', script, flush=True)
    if not script.rstrip(';').split(';')[-1].endswith(':exit'):
        script = script.rstrip(';') + ';idle=1000000:exit'
    sock = out + '.qmp.sock'
    if os.path.exists(sock): os.unlink(sock)
    env = dict(os.environ, FRN_INPUT=script)
    if trace: env['FRN_ETRACE'] = trace
    log = open(out + '.log', 'w')
    q = subprocess.Popen([qemu, '-machine', 'k10d', '-bios', bios, '-display', 'none', '-serial', 'null',
                          '-monitor', 'none', '-qmp', 'unix:%s,server,nowait' % sock]
                         + os.environ.get('FRN_QEMU_ARGS', '').split(),     # e.g. '-trace pflash_*'
                         env=env, stderr=log, stdout=subprocess.DEVNULL)
    s = None
    for _ in range(200):
        try:
            s = socket.socket(socket.AF_UNIX); s.connect(sock); break
        except OSError:
            s = None; time.sleep(0.05)
    if s is None:
        q.kill(); sys.exit('could not reach QMP')
    f = s.makefile('rw')
    def send(o): f.write(json.dumps(o) + '\n'); f.flush()
    f.readline(); send({'execute': 'qmp_capabilities'}); f.readline()
    # blocking reads (a socket timeout leaves the file object unusable); the watchdog ends the run
    import threading
    threading.Timer(tmo, lambda: (print('timeout: killing the emulator', flush=True), q.kill())).start()
    k = 0
    while True:
        try:
            line = f.readline()
        except OSError:
            break
        if not line: break
        m = json.loads(line)
        if m.get('event') == 'STOP':
            png = '%s_%d.png' % (out, k); k += 1
            send({'execute': 'screendump', 'arguments': {'filename': png, 'format': 'png'}})
            send({'execute': 'cont'})
            print('pause %d -> %s' % (k - 1, png), flush=True)
    rc = q.wait(); log.close()
    for t in threading.enumerate():
        if isinstance(t, threading.Timer): t.cancel()
    text = open(out + '.log', encoding='utf-8', errors='replace').read().strip()
    print(text)
    # PASS = every step ran (the script always ends in exit); FAIL = a step missed its deadline
    # (exit 3) or the emulator died / hung
    # ...and the emulator must have got to the script's final step: a guest power-off or crash can
    # also exit 0 part-way (build 108 stopped after step 6 and was reported PASS)
    nsteps = len([s for s in script.rstrip(';').split(';') if s.strip()])
    ok = rc == 0 and '[input] FAIL' not in text and \
         re.search(r'\[input\] step %d .*:exit ' % (nsteps - 1), text) is not None
    print('RESULT: %s (emulator exit %s)' % ('PASS' if ok else 'FAIL', rc))
    sys.exit(0 if ok else 1)

if __name__ == '__main__':
    main()
