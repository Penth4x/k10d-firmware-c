#!/usr/bin/env python3
"""emulator_regression.py -- behaviours of qemu-system-frn on the STOCK firmware that must not regress.

These test the EMULATOR (board + companion CPU model), so they run the stock image (FWDC162B.BIN),
never a candidate. Each case boots stock with a fixed environment and checks one observable:

  first_boot_bit6     first_boot with 0x50000107 bit 6 high (FRN_GPIO107=c0) shows the same screens
                      as with it low (the default): the application does not depend on that input.
  menu_bit3           with MENU held at power-on (FRN_BOOT_MENU=1) the main CPU reads 0x50000106
                      bit 3 high (driven by the companion's P3.0); without MENU it never does.
  recovery_raw        boot block + strap override + a raw image at sector 0: the boot block reads
                      the card and the recovery flasher runs from RAM (0x8000xxxx).
  recovery_fallthru   boot block + strap override + an ordinary FAT card: the boot block reads
                      sector 0, rejects it, and the application boots and reads the card itself.
  recovery_nostrap    boot block, no strap override, raw image at sector 0: the boot block never
                      reads the card; the application boots.
  mode1_bit6_low      bit 6 low + KB421B.BIN on a FAT card: the application enters the factory
                      updater (run_update_state_machine 0x10468070).
  mode1_bit6_high     bit 6 high + the same card: it does not.
  capture             scripts/scenarios/capture.txt on a blank card: DCIM/100PENTX/IMGP0001.JPG is
                      written and decodes (3872x2592).

Usage: emulator_regression.py [--qemu PATH] [--stock FWDC162B.BIN] [--work DIR] [--jobs N] [case ...]
Exit status 0 when every selected case passes.
"""
import argparse, glob, io, os, re, shutil, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
IDLE_IGNORE = {'FRN_INPUT_IDLE_IGNORE': '2,5,6,23'}
BASE = {'FRN_COMPANION': '1', 'FRN_CAP_MODEL': '1'}


def scenario(name, head=None):
    """the steps of scripts/scenarios/<name>.txt (comments and #env lines dropped); head=N keeps the first N"""
    txt = ''.join(l.strip() for l in open(os.path.join(HERE, 'scenarios', name + '.txt')) if not l.startswith('#'))
    steps = [s for s in txt.split(';') if s]
    return ';'.join(steps[:head] if head else steps)


class Ctx:
    def __init__(self, a):
        self.qemu, self.stock, self.work = a.qemu, a.stock, a.work

    def card(self, name, files=(), raw=None):
        """a fresh 64 MiB card: MBR + FAT with files [(path, name_on_card)], or `raw` bytes at sector 0"""
        path = os.path.join(self.work, name + '.img')
        if raw is not None:
            img = bytearray(64 << 20); img[:len(raw)] = raw
            open(path, 'wb').write(img)
            return path
        args = ['python3', os.path.join(HERE, 'make_fat_card.py'), '--mbr', path, '64']
        if not files:
            readme = os.path.join(self.work, name + '.README.TXT'); open(readme, 'w').write('blank\n')
            files = [(readme, 'README.TXT')]
        args += ['%s=%s' % f for f in files]
        subprocess.run(args, check=True, stdout=subprocess.DEVNULL)
        return path

    def run(self, name, steps, env, timeout=900):
        """input_run.py on stock; returns (result_line, log_text, frames_dir)"""
        out = os.path.join(self.work, name)
        frames = out + '.frames'
        shutil.rmtree(frames, ignore_errors=True)
        e = dict(os.environ); e.update(BASE); e.update(env); e['FRN_FRAMES'] = frames
        p = subprocess.run(['python3', os.path.join(HERE, 'input_run.py'), self.stock, out, steps,
                            '--timeout', str(timeout - 60), '--qemu', self.qemu],
                           env=e, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=timeout)
        res = next((l for l in p.stdout.splitlines() if l.startswith('RESULT') or 'FAIL step' in l), p.stdout[-200:])
        log = open(out + '.log', errors='replace').read() if os.path.exists(out + '.log') else ''
        return res, log, frames


def frames_digests(d):
    sys.path.insert(0, HERE)
    import frames as FR
    return [f[2] for f in FR.load(d)]


def sd_reads(log):
    """callers of single/multi-block reads of the card, in order: [(cmd, arg, pc)]"""
    out, last = [], None
    for l in log.splitlines():
        m = re.match(r'\[sd\] (CMD1[78]) \(0x[0-9a-f]+\) arg (0x[0-9a-f]+)', l)
        if m: last = [m.group(1), int(m.group(2), 16), None]; out.append(last); continue
        m = re.match(r'\[sd\]\s+from pc (0x[0-9a-f]+)', l)
        if m and last is not None and last[2] is None: last[2] = int(m.group(1), 16)
    return out


SDLOG = {'FRN_SD_LOG': '1', 'FRN_SD_LOG_CALLER': '1'}
BOOTBLOCK = {'FRN_ENTRY': '100F0000', 'FRN_SD_EJECT_MS': '5000'}
in_bootblock = lambda pc: pc is not None and 0x100F0000 <= pc < 0x10100000


def case_first_boot_bit6(c):
    fb = scenario('first_boot')
    r0, _, f0 = c.run('fb_bit6_low', fb, dict(IDLE_IGNORE, FRN_CARD_SLOT='0'))
    r1, _, f1 = c.run('fb_bit6_high', fb, dict(IDLE_IGNORE, FRN_CARD_SLOT='0', FRN_GPIO107='c0'))
    a, b = frames_digests(f0), frames_digests(f1)
    ok = 'PASS' in r0 and 'PASS' in r1 and a == b and len(a) >= 20
    return ok, 'bit6 low: %s, %d screens; bit6 high: %s, %d screens; identical: %s' % (r0, len(a), r1, len(b), a == b)


def case_menu_bit3(c):
    seen = {}
    for m in (0, 1):
        env = dict(BOOTBLOCK, FRN_COMPANION_UARTLOG='1')
        if m: env['FRN_BOOT_MENU'] = '1'
        _, log, _ = c.run('menu%d' % m, 'insns=40000000~41000000:exit', env, timeout=600)
        vals = [int(v, 16) for v in re.findall(r'link main reads lines 0x([0-9a-f]+)', log)[:8]]
        seen[m] = vals
    ok = any(v & 0x08 for v in seen[1]) and not any(v & 0x08 for v in seen[0])
    return ok, 'line values seen by the main CPU -- MENU held: %s; not held: %s' % (
        [hex(v) for v in seen[1]], [hex(v) for v in seen[0]])


def case_recovery_raw(c):
    card = c.card('rec_raw', raw=open(c.stock, 'rb').read()[:8 << 20])
    _, log, _ = c.run('recovery_raw', 'insns=300000000~301000000:exit',
                      {**BOOTBLOCK, **SDLOG, 'FRN_RECOVERY_STRAPS': '1', 'FRN_SD': card, 'FRN_PC_SAMPLE': '2000000'})
    reads = sd_reads(log)
    pcs = [int(p, 16) for p in re.findall(r'\[pc\] main (0x[0-9a-f]+)', log)]
    in_flasher = sum(1 for p in pcs if 0x80000000 <= p < 0x80001000)
    ok = bool(reads) and in_bootblock(reads[0][2]) and in_flasher > 0
    return ok, 'first card read from pc %s; %d PC samples in the RAM flasher' % (
        hex(reads[0][2]) if reads and reads[0][2] else None, in_flasher)


def case_recovery_fallthru(c):
    card = c.card('rec_fat', files=[(c.stock, 'FWDC162B.BIN')])
    _, log, _ = c.run('recovery_fallthru', 'insns=60000000~61000000:exit',
                      {**BOOTBLOCK, **SDLOG, 'FRN_RECOVERY_STRAPS': '1', 'FRN_SD': card}, timeout=600)
    reads = sd_reads(log)
    first_bb = bool(reads) and in_bootblock(reads[0][2]) and reads[0][1] == 0
    app_after = any(r[2] is not None and 0x10010000 <= r[2] < 0x100F0000 or (r[2] or 0) >= 0x10100000
                    for r in reads[1:])
    return first_bb and app_after, 'reads (cmd, sector, caller): %s' % [
        (r[0], r[1], hex(r[2]) if r[2] else None) for r in reads[:4]]


def case_recovery_nostrap(c):
    card = c.card('rec_nostrap', raw=open(c.stock, 'rb').read()[:8 << 20])
    _, log, _ = c.run('recovery_nostrap', 'insns=60000000~61000000:exit',
                      {**BOOTBLOCK, **SDLOG, 'FRN_SD': card}, timeout=600)
    reads = sd_reads(log)
    ok = bool(reads) and not any(in_bootblock(r[2]) for r in reads)
    return ok, 'reads (cmd, sector, caller): %s' % [(r[0], r[1], hex(r[2]) if r[2] else None) for r in reads[:3]]


def _mode1(c, name, gpio):
    card = c.card(name, files=[(c.stock, 'KB421B.BIN')])
    res, _, _ = c.run(name, 'pc=0x10468070~400000000:exit', dict(FRN_GPIO107=gpio, FRN_SD=card))
    return res


def case_mode1_bit6_low(c):
    res = _mode1(c, 'mode1_low', '80')
    return 'PASS' in res, 'run_update_state_machine reached: %s' % res


def case_mode1_bit6_high(c):
    res = _mode1(c, 'mode1_high', 'c0')
    return 'FAIL' in res and 'not reached' in res, 'run_update_state_machine must NOT be reached: %s' % res


def case_capture(c):
    card = c.card('capture')
    res, _, _ = c.run('capture', scenario('capture'), dict(IDLE_IGNORE, FRN_SD=card, FRN_CARD_SLOT='0'), timeout=3000)
    sys.path.insert(0, HERE)
    jpeg = fat_read(card, ['DCIM', '100PENTX', 'IMGP0001.JPG'])
    size = None
    if jpeg:
        from PIL import Image
        im = Image.open(io.BytesIO(jpeg)); im.load(); size = im.size
    return 'PASS' in res and size == (3872, 2592), '%s; IMGP0001.JPG %s' % (
        res, '%d bytes, decodes %dx%d' % (len(jpeg), *size) if size else 'missing')


def fat_read(path, parts):
    """read a file from the FAT16/FAT12 card image (MBR partition or superfloppy)"""
    d = open(path, 'rb').read()
    base = struct.unpack_from('<I', d, 446 + 8)[0] * 512 if d[510:512] == b'\x55\xaa' and d[450] in (1, 4, 6, 0xe) else 0
    bps, spc = struct.unpack_from('<H', d, base + 11)[0], d[base + 13]
    res = struct.unpack_from('<H', d, base + 14)[0]; nf = d[base + 16]
    ne = struct.unpack_from('<H', d, base + 17)[0]; spf = struct.unpack_from('<H', d, base + 22)[0]
    fat = base + res * bps; root = base + (res + nf * spf) * bps; data = root + ne * 32; cl = spc * bps
    def chain(c):
        out = b''
        while 2 <= c < 0xfff8:
            out += d[data + (c - 2) * cl: data + (c - 1) * cl]; c = struct.unpack_from('<H', d, fat + c * 2)[0]
        return out
    raw = d[root:root + ne * 32]
    for i, want in enumerate(parts):
        hit = None
        for o in range(0, len(raw), 32):
            e = raw[o:o + 32]
            if not e or e[0] == 0: break
            if e[0] == 0xe5 or e[11] == 0x0f: continue
            n = e[:8].decode('latin1').strip(); x = e[8:11].decode('latin1').strip()
            if (n + ('.' + x if x else '')).upper() == want.upper():
                hit = (struct.unpack_from('<H', e, 26)[0], struct.unpack_from('<I', e, 28)[0]); break
        if not hit: return None
        raw = chain(hit[0])
        if i == len(parts) - 1: return raw[:hit[1]]
    return None


CASES = [(n[5:], f) for n, f in sorted(globals().items()) if n.startswith('case_')]


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--qemu', default=os.environ.get('HARNESS_QEMU', '/home/memorai/qemu-frn/build/qemu-system-frn'))
    ap.add_argument('--stock', default=os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN'))
    ap.add_argument('--work', default=None, help='scratch directory (default: a new temporary one)')
    ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('cases', nargs='*', help='subset to run: %s' % ' '.join(n for n, _ in CASES))
    a = ap.parse_args()
    a.work = a.work or tempfile.mkdtemp(prefix='emureg_', dir=os.environ.get('CLAUDE_JOB_DIR'))
    os.makedirs(a.work, exist_ok=True)
    sel = [(n, f) for n, f in CASES if not a.cases or n in a.cases]
    c = Ctx(a)
    def one(nf):
        n, f = nf
        try: ok, detail = f(c)
        except Exception as ex: ok, detail = False, 'error: %r' % ex
        return n, ok, detail
    with ThreadPoolExecutor(a.jobs) as ex:
        results = list(ex.map(one, sel))
    for n, ok, detail in results:
        print('%-20s %s  %s' % (n, 'PASS' if ok else 'FAIL', detail))
    bad = sum(1 for _, ok, _ in results if not ok)
    print('%d/%d passed (qemu %s, stock %s, work %s)' % (len(results) - bad, len(results), a.qemu, a.stock, a.work))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
