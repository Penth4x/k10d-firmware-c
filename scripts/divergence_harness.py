#!/usr/bin/env python3
"""divergence_harness.py — the local model runs the firmware-fixing loop; the driver judges.

The method (DEBUGGING_METHODOLOGY.md) as a harness:

  DRIVER (deterministic)                         MODEL (local qwen on llama-server, tools only)
  1 build cpu/build.sh
  2 gate: stock share ~0.3%, 1.2G etr diff 43/43,
    no [BADPC]                    ── divergence ──> investigate with tools, fix the CLASS (run a
  3 scenario (first_boot.txt)                       fixer) or the function (write_source, from
  4 failing step -> trace it on stock + candidate   stock evidence), compile, submit(class,
    -> etr diff = the CASE                          summary, evidence)
  5 rebuild + gate + scenario  <────── submit ──────
    accept: build ok, gate ok, scenario no worse, the targeted divergence moved/gone
    reject: revert every edit, tell the model why, next attempt
  6 accepted -> (optionally) commit, next case

The model never decides acceptance. Every edit is confined to cpu/src and cpu/include/funcs.h and
reverted on rejection. The cpu/ tree must be clean (committed) when the harness starts.

  divergence_harness.py [--cases N] [--attempts K] [--commit] [--turns T] [--scenario FILE]
Logs and session transcripts: cpu/out/harness/.
"""
import argparse, datetime, difflib, glob, hashlib, json, os, re, subprocess, sys, time, urllib.request

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from audit_regunset_subst import mask_comments as A_mask      # comments blanked, offsets kept
TRACES = '/home/memorai/k10d-re/traces'
STOCK_BIN = '/home/memorai/k10d-re/FWDC162B.BIN'
QEMU = os.environ.get('HARNESS_QEMU', '/home/memorai/qemu-frn/build/qemu-system-frn')
CAND_BIN = os.path.join(ROOT, 'cpu', 'out', 'candidate_FWDC162B.BIN')
WORK = os.path.join(ROOT, 'cpu', 'out', 'harness')
LLM = os.environ.get('HARNESS_LLM', 'http://localhost:8841/v1/chat/completions')
MODEL = os.environ.get('HARNESS_MODEL', 'qwen3.8-27b')
HW_MODES = {
    # the companion MCU as a second FR CPU (qemu default) plus the capture model, which FRN_SUBCPU=1 used to imply
    'full': {'FRN_COMPANION': '1', 'FRN_CAP_MODEL': '1', 'FRN_INPUT_IDLE_IGNORE': '2,5,6,23'},
    # the k10d_cpucom.c message model instead of the companion CPU
    'stub': {'FRN_COMPANION': '0'},
}
_HW_MODE_KEYS = sorted({k for v in HW_MODES.values() for k in v})
HW_MODE = os.environ.get('HARNESS_HW_MODE', 'full')
if HW_MODE not in HW_MODES:
    raise ValueError('unknown HW_MODE %r (expected one of %s)' % (HW_MODE, sorted(HW_MODES)))

def hw_env(mode=None):
    m = HW_MODE if mode is None else mode
    if m not in HW_MODES:
        raise ValueError('unknown HW_MODE %r (expected one of %s)' % (m, sorted(HW_MODES)))
    return dict(HW_MODES[m])

def _build_env():
    e = dict(os.environ, SOFTUNE='/home/memorai/k10d-re/softune', FW131=STOCK_BIN,
             FRN_ETRACE_REGS='1')     # traces carry r8-r11 at every call/return (clobber_check)
    for k in _HW_MODE_KEYS:
        e.pop(k, None)
    e.update(hw_env())
    return e

ENV = _build_env()

def qemu_env(extra_env=None):
    """Environment for every QEMU invocation, always matching the active HW_MODE."""
    e = dict(ENV)
    for k in _HW_MODE_KEYS:
        e.pop(k, None)
    e.update(hw_env())
    if extra_env:
        e.update(extra_env)
    return e

def hw_mode_note():
    if HW_MODE == 'full':
        return ('The 0xC0000 companion CPU is emulated (real CPUCOM traffic), '
                'so differences in that traffic are real, not stub artefacts.')
    return ''

# The scenario's own environment ("#env KEY=VALUE" lines in the scenario file), for its runs only --
# never the boot gate. FRN_SD=@fatcard: a partitioned FAT card holding stock FWDC162B.BIN, built once.
SCENARIO_ENV = {}
# the case traces also log the companion link (every byte, with the main CPU's icount at its write), so a
# link message maps to the call that sent it in the same run's trace (link_lead)
LINKLOG_ENV = {'FRN_COMPANION_UARTLOG': '1', 'FRN_SD_LOG': '1', 'FRN_SD_LOG_CALLER': '1'}   # + the SD card's commands (sd_diff)

def scenario_env(path):
    env = {}
    for l in open(path):
        m = re.match(r'#env\s+(\w+)=(.*)$', l.rstrip('\n'))
        if m: env[m.group(1)] = m.group(2).strip()
    return env

def scenario_card(spec):
    """the card image file an FRN_SD value names (@fatcard / @blankcard / @modsetcard are built on first use):
    @fatcard holds the stock update file, @blankcard only a README (no DCIM -- the camera makes it),
    @modsetcard holds MODSET.TXT ([OPEN_DEBUG_MENU]) for the card-door debug-menu scenario"""
    if spec == '@blankcard':
        card = os.path.join(TRACES, 'harness_blankcard.img')
        if not os.path.exists(card):
            readme = card + '.README.TXT'
            open(readme, 'w').write('blank\n')
            subprocess.run(['python3', os.path.join(HERE, 'make_fat_card.py'), '--mbr', card + '.tmp', '64',
                            '%s=README.TXT' % readme], check=True, stdout=subprocess.DEVNULL)
            os.rename(card + '.tmp', card)
        return card
    if spec == '@modsetcard':
        card = os.path.join(TRACES, 'harness_modsetcard.img')
        if not os.path.exists(card):
            modset = card + '.MODSET.TXT'
            open(modset, 'w').write('[OPEN_DEBUG_MENU]\r\n')
            subprocess.run(['python3', os.path.join(HERE, 'make_fat_card.py'), '--mbr', card + '.tmp', '64',
                            '%s=MODSET.TXT' % modset], check=True, stdout=subprocess.DEVNULL)
            os.rename(card + '.tmp', card)
        return card
    if spec.startswith('@modset:'):
        toks = [t.strip() for t in spec[len('@modset:'):].split('|') if t.strip()]
        h = hashlib.sha1('|'.join(toks).encode()).hexdigest()[:10]
        card = os.path.join(TRACES, 'harness_modset_%s.img' % h)
        if not os.path.exists(card):
            modset = card + '.MODSET.TXT'
            open(modset, 'w').write(''.join('[%s]\r\n' % t for t in toks))
            subprocess.run(['python3', os.path.join(HERE, 'make_fat_card.py'), '--mbr', card + '.tmp', '32',
                            '%s=MODSET.TXT' % modset], check=True, stdout=subprocess.DEVNULL)
            os.rename(card + '.tmp', card)
        return card
    if spec == '@autorun_v2':
        card = os.path.join(TRACES, 'harness_autorun421_v2.img')
        if not os.path.exists(card):
            ar = card + '.AUTORUN.421'
            open(ar, 'w').write(
                '// K10D full script engine v2 (verified %A-%J syntax)\r\n'
                '#DEFINE LIM 3\r\n'
                'ALLCLR\r\n'
                'CLS\r\n'
                'COLOR 7\r\n'
                'LANGUAGE 0\r\n'
                'PRINT "K10D V2"\r\n'
                '%A=1\r\n'
                '%A+=2\r\n'
                '%A++\r\n'
                '%A-=1\r\n'
                '%A--\r\n'
                '%A*=3\r\n'
                '%A/=2\r\n'
                '%A%=3\r\n'
                '%A|=4\r\n'
                '%A&=7\r\n'
                '%A^=1\r\n'
                '%A<<=1\r\n'
                '%A>>=1\r\n'
                '%B=0\r\n'
                'WHILE %B<LIM\r\n{\r\n%B++\r\n}\r\n'
                'IF %B==3\r\n{\r\nPRINT "IF OK"\r\n}\r\nELSE\r\n{\r\nPRINT "NO"\r\n}\r\n'
                'TIMERON\r\n'
                'WAIT 10\r\n'
                'TIMEROFF\r\n'
                'FILEOUT "CHKDAT_OK"\r\n'
                'FSEARCH "AUTORUN.421"\r\n'
                'PRINT "ALL DONE"\r\n'
                'END\r\n'
            )
            subprocess.run(['python3', os.path.join(HERE, 'make_fat_card.py'), '--mbr', card + '.tmp', '32',
                            '%s=AUTORUN.421' % ar], check=True, stdout=subprocess.DEVNULL)
            os.rename(card + '.tmp', card)
        return card
    if spec == '@autorun_full':
        card = os.path.join(TRACES, 'harness_autorun421_full.img')
        if not os.path.exists(card):
            ar = card + '.AUTORUN.421'
            open(ar, 'w').write(
                '// K10D full script engine exercise\r\n'
                '#DEFINE LIM 3\r\n'
                'ALLCLR\r\n'
                'CLS\r\n'
                'COLOR 7,0\r\n'
                'LANGUAGE 0\r\n'
                'PRINT "SCRIPT FULL"\r\n'
                '$0 = 1\r\n'
                '$1 = $0 + 2\r\n'
                'TIMERON 1\r\n'
                'WAIT 10\r\n'
                'TIMEROFF\r\n'
                'IF $0 == 1\r\n{\r\nPRINT "IF OK"\r\n}\r\nELSE\r\n{\r\nPRINT "ELSE"\r\n}\r\n'
                'WHILE $0 < LIM\r\n{\r\n$0 = $0 + 1\r\n}\r\n'
                'GOSUB %SUB1\r\n'
                'IFGOSUB $0 == 3 %SUB1\r\n'
                'FILEOUT "K10D_OK"\r\n'
                'FSEARCH "AUTORUN.421"\r\n'
                'IFGOTO $0 == 3 %DONE\r\n'
                'GOTO %DONE\r\n'
                '%SUB1\r\n'
                'PRINT "IN SUB"\r\n'
                'RETURN\r\n'
                '%DONE\r\n'
                'PRINT "ALL DONE"\r\n'
                'END\r\n'
            )
            subprocess.run(['python3', os.path.join(HERE, 'make_fat_card.py'), '--mbr', card + '.tmp', '32',
                            '%s=AUTORUN.421' % ar], check=True, stdout=subprocess.DEVNULL)
            os.rename(card + '.tmp', card)
        return card
    if spec == '@autorun':
        card = os.path.join(TRACES, 'harness_autorun421.img')
        if not os.path.exists(card):
            ar = card + '.AUTORUN.421'
            open(ar, 'w').write(
                '// K10D autorun test script\r\n#DEFINE N 2\r\nCLS\r\nCOLOR 7\r\n'
                'PRINT "HELLO K10D"\r\nTIMERON\r\nWAIT 10\r\nTIMEROFF\r\n'
                'FILEOUT "TEST_OK"\r\nGOSUB SUB1\r\nGOTO DONE\r\n'
                'SUB1:\r\nPRINT "IN SUB"\r\nRETURN\r\nDONE:\r\nEND\r\n'
            )
            subprocess.run(['python3', os.path.join(HERE, 'make_fat_card.py'), '--mbr', card + '.tmp', '32',
                            '%s=AUTORUN.421' % ar], check=True, stdout=subprocess.DEVNULL)
            os.rename(card + '.tmp', card)
        return card
    if spec == '@factorycard':
        card = os.path.join(TRACES, 'harness_factorycard_KB421B.img')
        if not os.path.exists(card):
            subprocess.run(['python3', os.path.join(HERE, 'make_fat_card.py'), '--mbr', card + '.tmp', '32',
                            '%s=KB421B.BIN' % STOCK_BIN], check=True, stdout=subprocess.DEVNULL)
            os.rename(card + '.tmp', card)
        return card
    if spec != '@fatcard': return spec
    card = os.path.join(TRACES, 'harness_fatcard_FWDC162B.img')
    if not os.path.exists(card):
        subprocess.run(['python3', os.path.join(HERE, 'make_fat_card.py'), '--mbr', card + '.tmp', '32',
                        '%s=FWDC162B.BIN' % STOCK_BIN], check=True, stdout=subprocess.DEVNULL)
        os.rename(card + '.tmp', card)
    return card

def stock_cache_hash(script_or_steps, mode=None, scenario=True):
    """Hash keying cached stock artefacts by HW_MODE, script/steps and the scenario's own environment."""
    m = HW_MODE if mode is None else mode
    if m not in HW_MODES:
        raise ValueError('unknown HW_MODE %r (expected one of %s)' % (m, sorted(HW_MODES)))
    body = ';'.join(script_or_steps) if isinstance(script_or_steps, (list, tuple)) else str(script_or_steps)
    # what stock does depends on the emulator too: the mode's settings and the qemu build are in the key,
    # so switching either regenerates the stock artefacts instead of comparing against another model's
    q = os.stat(QEMU) if os.path.exists(QEMU) else None
    body += '\0%s\0%s' % (sorted(HW_MODES[m].items()), (q.st_size, int(q.st_mtime)) if q else '')
    body += '\0clock=%s' % (os.environ.get('FRN_CLOCK') or 'calls')    # emulated-time base (qemu default: calls)
    if SCENARIO_ENV and scenario:
        body += '\0' + ';'.join('%s=%s' % kv for kv in sorted(SCENARIO_ENV.items()))
    return hashlib.sha1(('%s\0%s' % (m, body)).encode()).hexdigest()[:10]
FIXERS = {   # class fixers the model may run (name -> argv after the script); dry run unless apply
    'fix_frame_struct': ['fix_frame_struct.py'],
    'fix_stk_frame_alias': ['fix_stk_frame_alias.py'],
    'fix_mmio_single_store': ['fix_mmio_single_store.py'],
    'fix_unsigned_negative_compare': ['fix_unsigned_negative_compare.py'],
    'fix_e4167b': ['fix_e4167b.py', 'cpu/out/warnings.txt'],
    'resolve_regunset': ['resolve_regunset.py'],
    'check_vcall_forward': ['check_vcall_forward.py', '--widen', '--skip', 'menu_item_register'] +
                           sum([['--trace', os.path.join(TRACES, t)] for t in
                                ('stock_6g.etr', 'stock_key.etr', 'ok_stock.etr', 'disc1.etr', 'disc2.etr', 'disc3.etr')], []),
}

def log(*a):
    s = '[%s] ' % datetime.datetime.now().strftime('%H:%M:%S') + ' '.join(str(x) for x in a)
    print(s, flush=True)
    with open(os.path.join(WORK, 'harness.log'), 'a') as f: f.write(s + '\n')

def sh(cmd, timeout=None, cwd=ROOT, env=None):
    p = subprocess.run(cmd, shell=isinstance(cmd, str), cwd=cwd, env=env or ENV, capture_output=True, text=True,
                       errors='replace', timeout=timeout)
    return p.returncode, p.stdout + p.stderr

# ---------------------------------------------------------------- driver: build / gate / scenario
_TOOLCHAIN = re.compile(r'build\.sh|FASM911|FLNK911|fcc911s|F2MS|fplnks|fcpp', re.I)
def building():
    """a build of THIS tree is running (by command line or working directory). A build of another checkout
    (a git worktree has its own objects and wine prefix) does not touch this one and must not block it."""
    zroot = 'Z:' + ROOT.replace('/', '\\')
    for pid in os.listdir('/proc'):
        if not pid.isdigit() or int(pid) == os.getpid(): continue
        try:
            args = open('/proc/%s/cmdline' % pid, 'rb').read().replace(b'\0', b' ').decode('utf-8', 'replace')
            if not _TOOLCHAIN.search(args) or re.search(r'winedevice|wineserver', args, re.I): continue
            cwd = os.readlink('/proc/%s/cwd' % pid)
        except OSError:
            continue
        if ROOT in args or zroot.lower() in args.lower() or cwd == ROOT or cwd.startswith(ROOT + '/'):
            return True
    return False

FASM_TIMEOUT_RE = re.compile(r'FASM attempt \d+ failed/timed out')

def build_infra_failure(ok, errs, tail):
    """a failed build whose only failures are wine assembler timeouts: the toolchain, not the C"""
    return not ok and not errs and bool(FASM_TIMEOUT_RE.search(tail or ''))

def build():
    while building():
        log('a build is already running; waiting'); time.sleep(30)
    for attempt in range(2):
        rc, out = sh('./cpu/build.sh', timeout=7200)
        open(os.path.join(WORK, 'build.log'), 'w').write(out)
        errs = re.findall(r'^\s+(\w+)\s+(E\d{4}\w:.*)$', out, re.M)
        if not (attempt == 0 and build_infra_failure(rc == 0, errs, out)):
            break
        # wine's assembler times out under load (another tree building at the same time): that is the
        # toolchain, not the edit -- build once more before reporting a failure
        log('build: only wine assembler timeouts (FASM failed/timed out) -- retrying once')
        time.sleep(30)
    return rc == 0, errs, out[-3000:]

# The boot is over when the firmware stops running NEW code: quiet=N exits once no function has
# been called for the first time in N instructions (both images end at the same STATE, not at an
# instruction count -- the candidate needs more instructions for the same work). N must exceed the
# longest boot sleep: stock has three timed waits of 33.0M instructions with no new function; the
# last new function runs at 107.4M (stock) / 112.7M (candidate). The deadline fails a boot that
# never settles (a hang or a loop that keeps reaching new code).
BOOT_INPUT = 'quiet=50000000~400000000:exit'

def stock_boot_path(mode=None):
    m = HW_MODE if mode is None else mode
    return os.path.join(TRACES, 'stock_boot_quiet50m_%s_%s.etr' % (m, stock_cache_hash(BOOT_INPUT, mode=m, scenario=False)))

STOCK_BOOT = stock_boot_path()

def boot_trace(image, et, extra_env=None):
    rc, out = sh('FRN_INPUT=%s FRN_ETRACE=%s %s -machine k10d -bios %s -display none -serial null -monitor none'
                 % (BOOT_INPUT, et, QEMU, image), timeout=3600, env=qemu_env(extra_env))
    return rc, out

# Tasks that follow the companion MCU's timing diverge from stock in ANY build whose instruction counts
# differ -- stock itself diverges from stock when the companion runs at a slightly different speed. So,
# measured rather than assumed: stock is traced with the companion at FRN_COMPANION_RATIO 3 and 5 (its
# default is 4) and, per task, the earliest call at which stock diverges from itself is kept. A candidate
# divergence in such a task at or after that call is timing, not a regression; an earlier one still fails.
JITTER_RATIOS = (3, 5)

def first_div_call(line):
    m = re.search(r'divergence at call #(\d+)', line)
    return int(m.group(1)) if m else None

def stock_jitter(sb):
    """{task: earliest call at which stock diverges from itself under companion-timing jitter}"""
    cache = sb + '.jitter.json'
    if os.path.exists(cache): return json.load(open(cache))
    jit = {}
    for r in JITTER_RATIOS:
        jt = sb[:-4] + '_ratio%d.etr' % r
        if not os.path.exists(jt):
            rc, out = boot_trace(STOCK_BIN, jt, {'FRN_COMPANION_RATIO': str(r)})
            if rc != 0: return {}
        rc, diff = sh(['python3', os.path.join(HERE, 'etr.py'), 'diff', sb, jt, '--ctx', '0'], timeout=3600)
        for l in diff.splitlines():
            m = re.match(r'^(t\d+):', l)
            k = first_div_call(l) if m and 'identical' not in l else None
            if k is not None: jit[m.group(1)] = min(k, jit.get(m.group(1), k))
    json.dump(jit, open(cache, 'w'))
    return jit

def address_only_arg_div(line):
    """a 'first r4 ARG divergence' line whose stock and candidate first arguments are both RAM addresses"""
    m = re.match(r'^\S+: first r4 ARG divergence at call #\d+(?: \(cand #\d+\))?:\s+S: CALL [^(]*\((0x[0-9a-f]+)'
                 r'.*?\s{2,}C: CALL [^(]*\((0x[0-9a-f]+)', line)
    if not m: return False
    a, b = int(m.group(1), 16), int(m.group(2), 16)
    return a >= 0x80000000 and b >= 0x80000000

def gate():
    """regression over the boot (until it has settled): stock share, etr diff, BADPC"""
    sb = stock_boot_path()
    if not os.path.exists(sb):
        rc, out = boot_trace(STOCK_BIN, sb)
        if rc != 0: sys.exit('stock boot did not settle (%s): %s' % (BOOT_INPUT, out[-500:]))
    et = os.path.join(WORK, 'cand_boot.etr')
    rc, out = boot_trace(CAND_BIN, et)
    cm = snapshot_map(et)
    badpc = '[BADPC]' in out
    settled = rc == 0
    rc, share = sh(['python3', os.path.join(HERE, 'stock_share.py'), et, '--top', '0'], timeout=3600)
    m = re.search(r'\(([\d.]+)%\)', share); pct = float(m.group(1)) if m else 100.0
    rc, diff = sh(['python3', os.path.join(HERE, 'etr.py'), 'diff', sb, et, '--ctx', '6', '--deref'], timeout=3600,
                  env=dict(ENV, ETR_MAP=cm))
    bad = [l for l in diff.splitlines() if re.match(r'^t\d+:', l) and 'identical' not in l]
    # a first-argument difference where both values are RAM addresses is heap/stack layout (the tasks
    # interleaved a little differently, one object landed elsewhere), not a regression; a small value
    # (a delay, an id) or a differing ROM pointer still fails
    layout = [l for l in bad if address_only_arg_div(l)]
    bad = [l for l in bad if l not in layout]
    jit = stock_jitter(sb) if bad else {}
    timing = [l for l in bad if l.split(':')[0] in jit and (first_div_call(l) or 0) >= jit[l.split(':')[0]]]
    bad = [l for l in bad if l not in timing]
    ident = len(re.findall(r'^t\d+: \d+ calls identical', diff, re.M))
    ok = settled and not badpc and pct < 1.0 and not bad
    return ok, dict(settled=settled, badpc=badpc, stock_share=pct, identical=ident, diverging=bad, timing=timing,
                    layout=layout, diff=diff,
                    stock=sb, cand=et, cand_map=cm, out=out[-4000:])

def scenario_steps(path):
    return [s for s in ''.join(l for l in open(path) if not l.startswith('#')).replace('\n', '').split(';') if s.strip()]

def run_scenario(steps, prefix, trace=None, image=CAND_BIN, extra_env=None, frames=None):
    """frames=<dir>: also capture every screen shown (qemu-frn FRN_FRAMES; frames.py compares them)"""
    cmd = ['python3', os.path.join(HERE, 'input_run.py'), image, prefix, ';'.join(steps),
           '--qemu', QEMU, '--timeout', '3000']        # a full user_update is ~30-33 min on the call clock
    if trace: cmd += ['--trace', trace]
    env = qemu_env(dict(SCENARIO_ENV, **(extra_env or {})))
    if env.get('FRN_SD'):
        # a private copy per run: the card is read-write, and a candidate that writes it must not
        # change what the next run (or stock) sees
        import shutil
        if env['FRN_SD'] == '@selfcard':
            # a SELF-update: the card holds this image's own update file (its first 0x840000 bytes), so each
            # build updates to the firmware it already runs -- a no-op for the flasher on stock and candidate alike
            upd = prefix + '.update.bin'
            with open(image, 'rb') as f, open(upd, 'wb') as g: g.write(f.read(os.path.getsize(STOCK_BIN)))
            subprocess.run(['python3', os.path.join(HERE, 'make_fat_card.py'), '--mbr', prefix + '.card.img', '32',
                            '%s=FWDC162B.BIN' % upd], check=True, stdout=subprocess.DEVNULL)
        else:
            shutil.copyfile(scenario_card(env['FRN_SD']), prefix + '.card.img')
        env['FRN_SD'] = prefix + '.card.img'
    if frames:
        import shutil
        shutil.rmtree(frames, ignore_errors=True); env['FRN_FRAMES'] = frames
    rc, out = sh(cmd, timeout=3600, env=env)
    done = [int(x) for x in re.findall(r'\[input\] step (\d+) ', out)]
    fail = re.search(r'FAIL step (\d+)', out)
    step_ic = {int(k): int(v) for k, v in re.findall(r'\[input\] step (\d+) .*? ic=(\d+)', out)}
    return dict(passed='RESULT: PASS' in out, reached=max(done) if done else -1, step_ic=step_ic, frames=frames,
                fail_step=int(fail.group(1)) if fail else None, badpc='[BADPC]' in out, out=out[-4000:])


def stock_frames(steps):
    """the screens stock shows for this scenario (run once per mode+script, kept with the stock traces):
    (frames dir, step -> icount)"""
    h = stock_cache_hash(steps)
    d = os.path.join(TRACES, 'harness_frames_%s' % h)
    meta = d + '.steps.json'
    if not (os.path.exists(os.path.join(d, 'frames.txt')) and os.path.exists(meta)):
        r = run_scenario(steps, os.path.join(WORK, 'stock_frames_' + h), image=STOCK_BIN, frames=d)
        json.dump(r['step_ic'], open(meta, 'w'))
    return d, {int(k): v for k, v in json.load(open(meta)).items()}


def screen_step(steps, j, stock_dir, stock_ic):
    """the scenario step to trace up to so that screen j has been shown: the first step stock fired after it"""
    import frames as FR
    sf = FR.load(stock_dir)
    ic = sf[j][1] if j < len(sf) else (sf[-1][1] if sf else 0)
    later = [k for k, v in sorted(stock_ic.items()) if v > ic]
    return min(later[0] + 1 if later else len(steps), len(steps))

def case_for_step(steps, k, frames=False, cand_trace=None):
    """trace the scenario up to the failing step k on stock and candidate (same script) and diff.
    frames=True: both runs also capture their screens (<trace>.frames/), FRAME records mark them in the traces.
    cand_trace: output path for the candidate trace (default WORK/cand_case.etr); pass a separate path from
    judge() so a rejected build never overwrites the case's own candidate trace."""
    script = [s.split('~')[0] if i == k else s for i, s in enumerate(steps[:k])] + ['idle=30000000:mark']
    script = [re.sub(r':pause$', ':mark', s) for s in script]
    h = stock_cache_hash(script)
    st = os.path.join(TRACES, 'harness_stock_%s.etr' % h)
    if not os.path.exists(st) or (frames and not os.path.exists(os.path.join(st + '.frames', 'frames.txt'))):
        run_scenario(script, os.path.join(WORK, 'stock_' + h), trace=st, image=STOCK_BIN,
                     frames=st + '.frames' if frames else None, extra_env=LINKLOG_ENV)
        if os.path.exists(os.path.join(WORK, 'stock_' + h) + '.log'):
            import shutil
            shutil.copyfile(os.path.join(WORK, 'stock_' + h) + '.log', st[:-4] + '.link.log')
    ar = st[:-4] + '.arity'
    if not os.path.exists(ar):      # which argument registers each stock function actually reads (arity_check)
        run_scenario(script, os.path.join(WORK, 'stock_ar_' + h), trace=os.path.join(WORK, 'stock_arity_tmp.etr'),
                     image=STOCK_BIN, extra_env={'FRN_ARITY': ar, 'FRN_ETRACE_REGS': '0'})
    ct = cand_trace or os.path.join(WORK, 'cand_case.etr')
    run_tag = os.path.splitext(os.path.basename(ct))[0]
    r = run_scenario(script, os.path.join(WORK, '%s_%s' % (run_tag, h)), trace=ct, frames=ct + '.frames' if frames else None,
                     extra_env=LINKLOG_ENV)
    cm = snapshot_map(ct)
    rc, diff = sh(['python3', os.path.join(HERE, 'etr.py'), 'diff', st, ct, '--ctx', '8', '--deref', '--timing'], timeout=3600,
                  env=dict(ENV, ETR_MAP=cm))
    return dict(stock=st, cand=ct, cand_map=cm, script=script, diff=diff, run=r,
                stock_link=st[:-4] + '.link.log', cand_link=os.path.join(WORK, '%s_%s.log' % (run_tag, h)))

_CMAP = None
def cand_fn(addr):
    """(name, offset, previous function's name) for a candidate code address, from the link map"""
    global _CMAP
    if _CMAP is None:
        _CMAP = sorted((int(m.group(1), 16), m.group(2)) for m in re.finditer(
            r'^\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+_(\w+)\s*$',
            open(os.path.join(ROOT, 'cpu', 'out', 'firmware.map'), encoding='latin-1').read(), re.M))
    import bisect
    i = bisect.bisect_right([a for a, _ in _CMAP], addr) - 1
    if i < 0: return None, 0, None
    return _CMAP[i][1], addr - _CMAP[i][0], (_CMAP[i - 1][1] if i > 0 else None)

def cand_fn_size(name):
    """bytes from a candidate function's start to the next symbol (its size, padding included)"""
    cand_fn(0)
    for k, (a, n) in enumerate(_CMAP):
        if n == name and k + 1 < len(_CMAP): return _CMAP[k + 1][0] - a
    return None

def crash_of(out):
    """the [BADPC] block of a run, resolved to functions. A wild ret at offset 0 of a function is
    normally the previous function's last instruction -- unless the function IS a bare ret (an empty
    stub): then it was entered with a bad rp, by a jump / tail call, and the trace tail says from where."""
    m = re.search(r'\[BADPC\][^\n]*\n[^\n]*FROM pc=0x([0-9a-f]+)\s+rp=0x([0-9a-f]+)\s+sp=0x([0-9a-f]+)[^\n]*\n[^\n]*', out)
    if not m: return None
    pc, rp = int(m.group(1), 16), int(m.group(2), 16)
    fn, off, prev = cand_fn(pc)
    kind = 'ret' if '*** ret' in m.group(0) else 'call'
    bare = kind == 'ret' and off == 0 and (cand_fn_size(fn) or 99) <= 4
    culprit = None if bare else (prev if (kind == 'ret' and off == 0) else fn)
    return dict(text=m.group(0), kind=kind, pc=pc, pc_fn='%s+0x%x' % (fn, off), fn=fn, bare=bare, culprit=culprit)

def crash_tail(trace, n=24, mapf=None):
    """the last calls/returns of the context that was running when the candidate crashed"""
    import etr, collections
    M = maps_for(mapf or (trace + '.map')); per = collections.defaultdict(lambda: collections.deque(maxlen=n)); last = None
    for r in etr.decode(trace):
        if r[2] in (0x20, 0x21, 0x22, 0x23):
            per[r[1]].append(r); last = r[1]
    if last is None: return None, ''
    return last, '    icount  event\n' + '\n'.join('%10d %s' % (r[0], etr.fmt(M, r, True)) for r in per[last])

def _format_crash_source(session, crash, max_chars=2400):
    """Return the crashing function's source (via read_source) with an explicit banner flagging any
    __frv_reg_unset(...) placeholders in it, so latent decompile bombs at a crash site are immediately
    visible in both case_text and try_fix."""
    if not crash or crash.get('bare'):
        return ''
    fn = crash.get('culprit') or crash.get('fn') or (crash.get('pc_fn') or '').split('+')[0]
    if not fn:
        return ''
    try:
        src = session.t_read_source(fn)
    except Exception as e_:
        return '(read_source(%s) failed: %s)' % (fn, e_)
    if not src or src.startswith('no C or assembly source'):
        return ''
    raw_lines = src.splitlines()
    is_c = bool(raw_lines and raw_lines[0].startswith('(C source,'))
    if raw_lines and raw_lines[0].startswith(('(C source,', '(ASSEMBLY,')):
        code_body = '\n'.join(raw_lines[1:])
    else:
        code_body = src
    masked = _c_mask(code_body)
    code_lines = code_body.splitlines()
    unset_hits = []
    unset_count = 0
    for idx, ml in enumerate(masked.splitlines()):
        n_occ = len(re.findall(r'\b__frv_reg_unset\b', ml))
        if n_occ:
            unset_count += n_occ
            unset_hits.append((idx + 1, code_lines[idx].strip()))
    blocks = []
    if unset_hits:
        hit_lines = '\n'.join('  line %d: %s' % (ln, txt) for ln, txt in unset_hits[:12])
        more = ('\n  ... (+%d more lines)' % (len(unset_hits) - 12)) if len(unset_hits) > 12 else ''
        blocks.append(
            'WARNING: %s contains %d __frv_reg_unset(...) placeholder(s) -- an unrecovered register '
            'argument (B-3c / decompile bomb) that passes garbage and commonly causes this crash. '
            'Check stock_disasm(%r) for the real register value(s):\n%s%s'
            % (fn, unset_count, fn, hit_lines, more)
        )
    heading = '--- C of %s ---' % fn if is_c else '--- source of %s ---' % fn
    overhead = sum(len(b) + 1 for b in blocks) + len(heading) + 1
    src_budget = max(400, max_chars - overhead)
    shown = src if len(src) <= src_budget else (
        src[:src_budget] + '\n... [truncated; call read_source(%r) for full file]' % fn
    )
    blocks.append('%s\n%s' % (heading, shown))
    return '\n'.join(blocks)

def summary_lines(diff):
    return [l for l in diff.splitlines() if re.match(r'^(t\d+|irq\d+|boot|sp[0-9a-f]+):', l) and 'identical' not in l]

def context_block(diff, ctx):
    out, on = [], False
    for l in diff.splitlines():
        if re.match(r'^(t\d+|irq\d+|boot|sp[0-9a-f]+):', l):
            on = l.startswith(ctx + ':') and 'identical' not in l
        if on: out.append(l)
    return '\n'.join(out)


def beyond_screen_frontier(case, after_diff, ctxs, session=None):
    """the contexts (of `ctxs`) whose first divergence in `after_diff` lies, in STOCK time, after stock showed the
    case's first differing screen: the original candidate never got that far, so a divergence there is newly
    reached ground (the next difference), not damage the edit did. Empty for non-screen cases."""
    import frames as FR
    scr = case.get('screen_sig')
    if not scr or not ctxs:
        return set()
    sf = FR.load(case['stock'] + '.frames')
    if scr[0] >= len(sf):
        return set()
    frontier = sf[scr[0]][1]                              # stock icount at which stock showed that screen
    seq = (session or Session(case))._seq('stock')
    out = set()
    for ctx in ctxs:
        line = next((l for l in summary_lines(after_diff) if l.startswith(ctx + ':')), '')
        m = re.search(r'(?:divergence at call|ARG divergence at call) #(\d+)', line)
        st = seq.get(ctx) or []
        if not m or not st:
            continue
        k = int(m.group(1))
        ic = st[k][2][0] if k < len(st) else st[-1][2][0]   # when stock reached that call
        if ic > frontier:
            out.add(ctx)
    return out


def _compare_task_diffs(before_diff, after_diff):
    """compare task-context (tNN) divergence points between two etr diff outputs.
    Returns (worse, better, changed, rows) where rows holds (ctx, verdict, before_lines, after_lines)."""
    before = [l for l in summary_lines(before_diff) if l.startswith('t')]
    after = [l for l in summary_lines(after_diff) if l.startswith('t')]
    def first_div(lines):
        ks = [int(m.group(1)) for l in lines
              for m in [re.search(r'(?:divergence at call|ARG divergence at call) #(\d+)', l)] if m]
        return min(ks) if ks else None
    worse = []; better = []; changed = False; rows = []
    for ctx in sorted(set(l.split(':')[0] for l in before + after)):
        b = [l for l in before if l.startswith(ctx + ':')]; a = [l for l in after if l.startswith(ctx + ':')]
        if b != a:
            changed = True
            fb, fa = first_div(b), first_div(a)
            if fa is None: verdict = 'FIXED: now identical to stock'
            elif fb is None: verdict = 'REGRESSION: was identical, now diverges at #%d' % fa
            elif fa < fb: verdict = 'REGRESSION: diverges EARLIER (#%d, was #%d) -- your edit broke an earlier path' % (fa, fb)
            elif fa > fb: verdict = 'progress: diverges later (#%d, was #%d)' % (fa, fb)
            else: verdict = 'same divergence point, details changed'
            (worse if verdict.startswith('REGRESSION') else better if verdict.startswith(('FIXED', 'progress')) else []).append(ctx)
            rows.append((ctx, verdict, b, a))
    return worse, better, changed, rows

# ---------------------------------------------------------------- the model's tools
_SRC_INDEX_CACHE = {}


def _fn_stem(fn):
    """normalize a function name, symbol (_foo), or cpu/src path (cpu/src/.../foo.c) to its bare stem"""
    s = (fn or '').strip()
    if '/' in s or s.endswith('.c'):
        s = os.path.basename(s)
        if s.endswith('.c'):
            s = s[:-2]
    return s


def _src_index():
    """cached (c_map, asm_map) for current ROOT:
    c_map[stem] = 'cpu/src/<unit>/<stem>.c'; asm_map[stem_or_label] = 'cpu/gen/<file>.asm'"""
    cached = _SRC_INDEX_CACHE.get(ROOT)
    if cached is not None:
        return cached
    c_map = {}
    src_root = os.path.join(ROOT, 'cpu', 'src')
    if os.path.isdir(src_root):
        try:
            for unit in os.scandir(src_root):
                if not unit.is_dir():
                    continue
                for ent in os.scandir(unit.path):
                    if ent.name.endswith('.c') and ent.is_file():
                        c_map[ent.name[:-2]] = os.path.relpath(ent.path, ROOT)
        except OSError:
            pass
    asm_map = {}
    gen_root = os.path.join(ROOT, 'cpu', 'gen')
    if os.path.isdir(gen_root):
        try:
            for ent in sorted(os.scandir(gen_root), key=lambda e: e.name):
                if not (ent.name.endswith('.asm') and ent.is_file()):
                    continue
                rel = os.path.relpath(ent.path, ROOT)
                stem = ent.name[:-4]
                asm_map.setdefault(stem, rel)
                try:
                    with open(ent.path, errors='replace') as fh:
                        txt = fh.read()
                    for m in re.finditer(r'(?m)^_+(\w+):\s*$', txt):
                        asm_map.setdefault(m.group(1), rel)
                except OSError:
                    pass
        except OSError:
            pass
    _SRC_INDEX_CACHE[ROOT] = (c_map, asm_map)
    return c_map, asm_map


def src_path(fn):
    s = (fn or '').strip()
    if not s:
        return None
    src_root = os.path.abspath(os.path.join(ROOT, 'cpu', 'src'))
    if '/' in s and s.endswith('.c'):
        cand = os.path.abspath(os.path.join(ROOT, s))
        if cand.startswith(src_root + os.sep) and os.path.isfile(cand):
            return cand
    c_map, _ = _src_index()
    stem = _fn_stem(s)
    for k in (stem, stem.lstrip('_')):
        rel = c_map.get(k)
        if rel:
            p = os.path.join(ROOT, rel)
            if os.path.isfile(p):
                return p
    m = glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', stem + '.c'))
    if m:
        return m[0]
    if os.path.isdir(src_root):
        rc, out = sh(['grep', '-rl', '@k10d %s @' % stem, 'cpu/src'])
        if out.strip():
            return os.path.join(ROOT, out.split()[0])
    return None


def source_kind(fn):
    """classify a function name: ('C', relpath) | ('asm', relpath) | ('stock', None)"""
    s = (fn or '').strip()
    if not s or s == '?' or re.fullmatch(r'0x[0-9a-fA-F]+', s):
        return 'stock', None
    c_map, asm_map = _src_index()
    stem = _fn_stem(s)
    for k in (stem, stem.lstrip('_')):
        if k in c_map:
            return 'C', c_map[k]
    for k in (stem, stem.lstrip('_')):
        if k in asm_map:
            return 'asm', asm_map[k]
    return 'stock', None


def source_tag(fn):
    """compact inline source tag for call lists: '[C]' (editable C in cpu/src) or '[asm]'"""
    kind, _ = source_kind(fn)
    return '[C]' if kind == 'C' else '[asm]'


def source_banner(fn):
    """human-readable source origin for headers: editable C path vs assembly/stock"""
    kind, rel = source_kind(fn)
    if kind == 'C':
        return '(C source, editable: %s)' % rel
    if kind == 'asm':
        return '(ASSEMBLY, %s)' % rel
    return '(ASSEMBLY / stock ROM, not C)'


_FRAME_PRIM_SZ = {
    'uint8_t': 1, 'int8_t': 1, 'char': 1, 'signed char': 1, 'unsigned char': 1,
    'byte': 1, 'undefined1': 1, 'bool': 1,
    'uint16_t': 2, 'int16_t': 2, 'short': 2, 'ushort': 2, 'unsigned short': 2,
    'short int': 2, 'undefined2': 2,
    'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'unsigned int': 4,
    'long': 4, 'unsigned long': 4, 'float': 4, 'uintptr_t': 4, 'undefined4': 4,
    'uint64_t': 8, 'int64_t': 8, 'double': 8, 'long long': 8, 'unsigned long long': 8, 'undefined8': 8,
}
_STRUCT_LAYOUT_CACHE = {}
_FRAME_DECL_RE = re.compile(
    r'^[ \t]+(?!return\b|goto\b|case\b|else\b|sizeof\b|break\b|continue\b|typedef\b|extern\b)'
    r'((?:(?:const|volatile|unsigned|signed|struct)\s+)*\w+)\s*(\*+)?\s*'
    r'((?:a?[a-z]{1,4}Stack|local)_([0-9a-fA-F]+))\s*'
    r'(\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;[^\n]*\n',
    re.M,
)


def _c_mask(src):
    """replace C comments and string/char literals with spaces of identical length (preserving newlines)"""
    out = list(src)
    i, n = 0, len(src)
    while i < n:
        c = src[i]
        if c == '/' and i + 1 < n and src[i + 1] == '*':
            out[i] = ' '; out[i + 1] = ' '; i += 2
            while i < n and not (src[i] == '*' and i + 1 < n and src[i + 1] == '/'):
                if out[i] != '\n': out[i] = ' '
                i += 1
            if i + 1 < n:
                out[i] = ' '; out[i + 1] = ' '; i += 2
        elif c == '/' and i + 1 < n and src[i + 1] == '/':
            while i < n and src[i] != '\n':
                out[i] = ' '; i += 1
        elif c in ('"', "'"):
            q = c; out[i] = ' '; i += 1
            while i < n:
                ch = src[i]
                if out[i] != '\n': out[i] = ' '
                i += 1
                if ch == '\\' and i < n:
                    if out[i] != '\n': out[i] = ' '
                    i += 1
                elif ch == q:
                    break
        else:
            i += 1
    return ''.join(out)

_COND_C = re.compile(r'\bif\s*\(|\bwhile\s*\(|\bfor\s*\(|\?|&&|\|\|')
_COND_ASM = re.compile(r'(beq|bne|bc|bnc|bn|bp|bv|bnv|blt|bge|ble|bgt|bls|bhi)(:d)?\b')

def c_tests(src):
    """how many tests (if / while / for / ?: / && / ||) a C source makes, comments and literals ignored"""
    return len(_COND_C.findall(_c_mask(src)))

def stock_cond_branches(va):
    """conditional branches in stock's function at va (its whole catalogued body, not just up to the first
    ret); None when the catalog has no range for it"""
    import etr, bisect, frdis
    M = maps_for(None)
    k = bisect.bisect_right(M.starts, va) - 1
    if k < 0 or M.starts[k] != va or M.ends[k] <= va: return None
    n, pc = 0, va
    while pc < M.ends[k]:
        t, L = frdis.dis1(pc)
        if _COND_ASM.match(t): n += 1
        pc += L
    return n

def added_guards(rel, before, after):
    """'' or why the edit of one C file adds a test its stock function does not have: a NULL / range guard
    around a crash hides the crash and leaves the bad value (whose origin is the bug) in place. Counted, not
    parsed: the edit raised the C's number of tests above stock's number of conditional branches."""
    m = re.search(r'@k10d (\S+) @ 0x([0-9a-f]+)', after)
    if not m: return ''
    tb, ta = c_tests(before), c_tests(after)
    if ta <= tb: return ''
    sb = stock_cond_branches(int(m.group(2), 16))
    if sb is None or ta <= sb: return ''
    return ('%s: your edit adds a test (the C now makes %d, it made %d) but stock\'s %s has only %d conditional '
            'branch%s' % (rel, ta, tb, m.group(1), sb, '' if sb == 1 else 'es'))


_ROM_GLOBAL_REASON = (
    'cpu/link.opt only specifies -sc CODE=0x10840000 (no RAM DATA/BSS section), so fcc links '
    'writable non-const statics/globals into read-only flash ROM at 0x10A4xxxx where every store '
    'is silently lost and reads return 0/ROM. Use stack locals, existing stock SDRAM addresses '
    '(0x80xxxxxx), or `static const` for read-only tables.'
)


def _strip_pp_lines(masked):
    """Blank out preprocessor directive lines (including backslash continuations) preserving newlines."""
    out = []
    cont = False
    for line in masked.splitlines(True):
        if cont or re.match(r'^[ \t]*#', line):
            out.append('\n' if line.endswith('\n') else '')
            cont = line.rstrip('\r\n').endswith('\\')
        else:
            out.append(line)
            cont = False
    return ''.join(out)


def _extract_writable_decls(stmt, lineno, scope):
    """Given one comment/string-masked C declaration statement, return [(lineno, name, scope)]
    for every non-const (writable) static/global variable declared by it."""
    s = stmt.strip()
    if not s:
        return []
    if s.endswith(';'):
        s = s[:-1].strip()
    if scope == 'local':
        s = re.sub(r'^(?:[A-Za-z_]\w*\s*:\s*)+', '', s)
        if not re.match(r'^static\b', s):
            return []
    if not s:
        return []
    first_tok = re.match(r'^([A-Za-z_]\w*)', s)
    if not first_tok:
        return []
    if first_tok.group(1) in ('typedef', 'extern', 'return', 'goto', 'break', 'continue',
                              'case', 'default', 'else', 'if', 'for', 'while', 'switch', 'do'):
        return []
    res = []
    d = 0
    for ch in s:
        if ch == '{':
            if d == 0:
                res.append(' {} ')
            d += 1
        elif ch == '}':
            d = max(0, d - 1)
        elif d == 0:
            res.append(ch)
    flat = ''.join(res)
    parts = []
    cur = []
    pdepth = 0
    for ch in flat:
        if ch == '(':
            pdepth += 1
        elif ch == ')':
            pdepth = max(0, pdepth - 1)
        if ch == ',' and pdepth == 0:
            parts.append(''.join(cur))
            cur = []
        else:
            cur.append(ch)
    parts.append(''.join(cur))
    first = parts[0].split('=', 1)[0].strip()
    if re.fullmatch(r'(?:struct|union|enum)\s*(?:\w+\s*)?\{\}', first):
        return []

    def is_fn_proto(decl):
        if '(' not in decl:
            return False
        if re.search(r'\(\s*\*+\s*(?:const\s+|volatile\s+)*[A-Za-z_]\w*', decl):
            return False
        return True

    if '=' not in parts[0] and is_fn_proto(first):
        return []
    head_before_star = re.split(r'\*|\(', first, maxsplit=1)[0]
    base_has_const = bool(re.search(r'\bconst\b', head_before_star))
    skip_kw = {'void', 'int', 'char', 'short', 'long', 'unsigned', 'signed', 'float', 'double',
               'struct', 'union', 'enum', 'const', 'volatile', 'static'}
    found = []
    for idx, raw_part in enumerate(parts):
        lhs = raw_part.split('=', 1)[0].strip()
        if not lhs:
            continue
        if idx > 0 and '=' not in raw_part and is_fn_proto(lhs):
            continue
        m_fp = re.search(
            r'\(\s*(\*+(?:\s*(?:const|volatile))*\s*([A-Za-z_]\w*)(?:\s*\[[^\]]*\])*)\s*\)\s*\(',
            lhs,
        )
        if m_fp:
            inner = m_fp.group(1)
            name = m_fp.group(2)
            is_const = bool(re.search(r'\bconst\b', inner.rsplit('*', 1)[-1]))
        else:
            no_arr = re.sub(r'\[[^\]]*\]', '', lhs).strip()
            m_nm = re.search(r'\b([A-Za-z_]\w*)\s*$', no_arr)
            if not m_nm:
                continue
            name = m_nm.group(1)
            if name in skip_kw:
                continue
            if '*' in no_arr:
                is_const = bool(re.search(r'\bconst\b', no_arr.rsplit('*', 1)[-1]))
            else:
                is_const = base_has_const or bool(re.search(r'\bconst\b', no_arr[:m_nm.start()]))
        if not is_const:
            found.append((lineno, name, scope))
    return found


def _find_writable_static_or_global_vars(src):
    """Find all non-const file-scope variables (globals/statics) and function-scope `static`
    variables in C source `src`. Returns [(lineno, name, scope)]."""
    masked = _strip_pp_lines(_c_mask(src))
    hits = []
    depth = 0
    paren = 0
    line = 1
    stmt_start_line = 1
    buf = []
    in_fn_body = False
    for ch in masked:
        if ch == '\n':
            line += 1
        if ch == '(':
            paren += 1
            buf.append(ch)
        elif ch == ')':
            paren = max(0, paren - 1)
            buf.append(ch)
        elif ch == '{':
            cur_txt = ''.join(buf).strip()
            if depth == 0:
                if cur_txt.endswith(')') and '=' not in cur_txt:
                    in_fn_body = True
                    depth = 1
                    buf = []
                    stmt_start_line = line
                else:
                    depth = 1
                    buf.append(ch)
            else:
                if in_fn_body:
                    if re.match(r'^(?:[A-Za-z_]\w*\s*:\s*)*static\b', cur_txt) and (
                        '=' in cur_txt or re.search(r'\b(?:struct|union|enum)\b', cur_txt)
                    ):
                        buf.append(ch)
                    else:
                        buf = []
                        stmt_start_line = line
                else:
                    buf.append(ch)
                depth += 1
        elif ch == '}':
            if depth > 0:
                depth -= 1
            if in_fn_body:
                cur_txt = ''.join(buf).strip()
                if depth == 0:
                    in_fn_body = False
                    buf = []
                    stmt_start_line = line
                elif re.match(r'^(?:[A-Za-z_]\w*\s*:\s*)*static\b', cur_txt):
                    buf.append(ch)
                else:
                    buf = []
                    stmt_start_line = line
            else:
                buf.append(ch)
        elif ch == ';' and paren == 0:
            if not in_fn_body and depth == 0:
                stmt = ''.join(buf).strip()
                if stmt:
                    hits.extend(_extract_writable_decls(stmt, stmt_start_line, 'file'))
                buf = []
                stmt_start_line = line
            elif in_fn_body:
                b_txt = ''.join(buf)
                if b_txt.count('{') == b_txt.count('}'):
                    stmt = b_txt.strip()
                    if re.match(r'^(?:[A-Za-z_]\w*\s*:\s*)*static\b', stmt):
                        hits.extend(_extract_writable_decls(stmt, stmt_start_line, 'local'))
                    buf = []
                    stmt_start_line = line
                else:
                    buf.append(ch)
            else:
                buf.append(ch)
        else:
            if not buf and ch.strip():
                stmt_start_line = line
            if buf or ch.strip():
                buf.append(ch)
    return hits


def _check_new_writable_globals(old_src, new_src):
    """Return an error string if `new_src` introduces any writable static/global variable not
    already present in `old_src`; otherwise return None."""
    old_names = {nm for _, nm, _ in _find_writable_static_or_global_vars(old_src)} if old_src else set()
    new_hits = [(ln, nm, sc) for ln, nm, sc in _find_writable_static_or_global_vars(new_src) if nm not in old_names]
    if not new_hits:
        return None
    desc = ', '.join('%s (line %d, %s-scope)' % (nm, ln, sc) for ln, nm, sc in new_hits[:8])
    return 'REFUSED: new writable static/global variable(s) not allowed (%s). %s' % (desc, _ROM_GLOBAL_REASON)


def _git_head_source(rel):
    """Return file content at git HEAD for `rel` under ROOT, or None if unavailable/untracked."""
    try:
        r = subprocess.run(['git', 'show', 'HEAD:' + rel], capture_output=True, text=True, cwd=ROOT)
        return r.stdout if r.returncode == 0 else None
    except Exception:
        return None


def _struct_layout_table(root):
    """parse cpu/include/structs.h -> {struct_name: (size_bytes, align_bytes)}"""
    sp = os.path.join(root, 'cpu', 'include', 'structs.h')
    if not os.path.isfile(sp):
        return {}
    key = (sp, os.path.getmtime(sp))
    if key in _STRUCT_LAYOUT_CACHE:
        return _STRUCT_LAYOUT_CACHE[key]
    with open(sp, errors='replace') as fh:
        txt = fh.read()
    raw = {}
    for m in re.finditer(r'typedef\s+struct\s+(\w+)\s*\{(.*?)\}\s*\1\s*;', txt, re.S):
        fields = []
        for fm in re.finditer(
                r'^\s*((?:(?:const|volatile|unsigned|signed|struct)\s+)*\w+)\s*(\*+)?\s*\w+\s*'
                r'(\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;',
                m.group(2), re.M):
            fields.append((re.sub(r'\s+', ' ', fm.group(1).strip()), bool(fm.group(2)),
                           int(fm.group(4), 0) if fm.group(4) else 1))
        raw[m.group(1)] = fields
    resolved = {}
    for _ in range(4):
        progressed = False
        for name, fields in raw.items():
            if name in resolved:
                continue
            off = 0; max_al = 1; ok = True
            for ty, is_ptr, count in fields:
                if is_ptr:
                    es, al = 4, 4
                elif ty in _FRAME_PRIM_SZ:
                    es = _FRAME_PRIM_SZ[ty]; al = min(es, 4)
                elif ty in resolved:
                    es, al = resolved[ty]
                else:
                    ok = False; break
                if off % al:
                    off += al - (off % al)
                off += es * count
                if al > max_al:
                    max_al = al
            if ok:
                if off % max_al:
                    off += max_al - (off % max_al)
                resolved[name] = (off, max_al)
                progressed = True
        if not progressed:
            break
    _STRUCT_LAYOUT_CACHE[key] = resolved
    return resolved


def _type_size_align(ty, ptr, structs):
    if ptr:
        return 4, 4
    t = re.sub(r'\s+', ' ', ty.strip())
    for pref in ('const ', 'volatile ', 'struct '):
        if t.startswith(pref):
            t = t[len(pref):].strip()
    if t in _FRAME_PRIM_SZ:
        es = _FRAME_PRIM_SZ[t]
        return es, min(es, 4)
    if t in structs:
        return structs[t]
    return None, None


_STRUCT_FIELD_RE = re.compile(
    r'^\s*((?:(?:const|volatile|unsigned|signed|struct)\s+)*[A-Za-z_]\w*)\s*(\*+)?\s*'
    r'([A-Za-z_]\w*)\s*(\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;',
    re.M)
_GHIDRA_SUF_RE = re.compile(r'(?:Stack_|local_)([0-9a-fA-F]+)$')


def _scan_frame_locals(src_text, root=ROOT):
    """parse top-level Ghidra frame locals (*Stack_XX / local_XX) and anonymous top-level
    `struct { ... } _cfg_XX;` blocks.
    Returns (hdr, body, masked, fn_open, top_locs, nested_names, nested_offs, struct_blocks)."""
    k = src_text.find('@end */')
    hdr_end = k + len('@end */') if k >= 0 else 0
    hdr, body = src_text[:hdr_end], src_text[hdr_end:]
    masked = _c_mask(body)
    fn_open = masked.find('{')
    if fn_open < 0:
        return hdr, body, masked, -1, [], set(), set(), []
    # Identify intervals where brace depth > 1 (nested structs, inner blocks) so we only touch top-level locals.
    nested = []
    depth = 0; start_nest = None
    for idx, ch in enumerate(masked):
        if ch == '{':
            depth += 1
            if depth == 2:
                start_nest = idx
        elif ch == '}':
            if depth == 2 and start_nest is not None:
                nested.append((start_nest, idx + 1))
                start_nest = None
            depth = max(0, depth - 1)
    structs = _struct_layout_table(root)
    struct_blocks = []
    for a, b in nested:
        if not re.search(r'\bstruct\s*$', masked[max(fn_open, a - 40):a]):
            continue
        tm = re.match(r'\s*(\w+)\s*;', masked[b:])
        if not tm:
            continue
        svar = tm.group(1)
        inner_body = body[a + 1:b - 1]
        inner_masked = masked[a + 1:b - 1]
        members = []; off = 0; valid = True; first_ghidra = None
        for fm in _STRUCT_FIELD_RE.finditer(inner_masked):
            ty = re.sub(r'\s+', ' ', fm.group(1).strip())
            ptr = fm.group(2) or ''
            mname = fm.group(3)
            arr_s = fm.group(5)
            n = int(arr_s, 0) if arr_s else None
            es, al = _type_size_align(ty, ptr, structs)
            if es is None:
                valid = False; break
            if off % al:
                off += al - (off % al)
            gm = _GHIDRA_SUF_RE.search(mname)
            goff = int(gm.group(1), 16) if gm else None
            mrec = {'ty': ty, 'ptr': ptr, 'name': mname, 'n': n, 'es': es, 'al': al,
                    'size': es * (n or 1), 'rel': off, 'off': goff}
            if goff is not None and first_ghidra is None:
                first_ghidra = mrec
            members.append(mrec)
            off += mrec['size']
        if valid and members and first_ghidra is not None:
            base_off = first_ghidra['off'] + first_ghidra['rel']
            struct_blocks.append({
                'var': svar, 'open': a, 'close': b - 1, 'end': b + tm.end(),
                'members': members, 'member_names': {m['name'] for m in members},
                'member_offsets': {m['name']: m['rel'] for m in members},
                'base_off': base_off, 'cur_rel': off, 'end_off': base_off - off,
            })
    top_locs = []
    nested_names = set()
    nested_offs = set()
    for m in _FRAME_DECL_RE.finditer(body):
        if m.start() <= fn_open:
            continue
        if any(a <= m.start() < b for a, b in nested):
            nested_names.add(m.group(3))
            nested_offs.add(int(m.group(4), 16))
            continue
        ty, ptr, name, off_s, arr_s = m.group(1), m.group(2) or '', m.group(3), m.group(4), m.group(6)
        n = int(arr_s, 0) if arr_s else None
        es, al = _type_size_align(ty, ptr, structs)
        top_locs.append({
            'ty': ty, 'ptr': ptr, 'name': name, 'off': int(off_s, 16),
            'n': n, 'es': es, 'al': al, 'size': None if es is None else es * (n or 1),
            'is_struct': (not ptr) and (ty.strip() in structs),
            'start': m.start(), 'end': m.end(),
        })
    return hdr, body, masked, fn_open, top_locs, nested_names, nested_offs, struct_blocks


def _find_escaped_addr(masked, body, name):
    """if unary `&name` escapes (passed to a call, stored/assigned, returned, or cast/offset),
    return a short factual description of the first escape site; else None."""
    name_pat = r'\s*\.\s*'.join(re.escape(part) for part in name.split('.'))
    rx = re.compile(r'&\s*(?:\(\s*)*' + name_pat + r'\b')
    _CAST_INNER = re.compile(
        r'^\s*(?:(?:const|volatile|unsigned|signed|struct|union|enum|\w+)\s+)*'
        r'(?:const|volatile|unsigned|signed|struct|union|enum|\w+)\s*(?:\*\s*)*$')
    _KW = {'if', 'while', 'for', 'switch', 'sizeof', 'return'}
    for m in rx.finditer(masked):
        after = masked[m.end():]
        # Skip array element addressing like &auStack_a8[0] (standard array decay, not a scalar struct base)
        if re.match(r'\s*\[', after):
            continue
        # Distinguish unary & from binary bitwise & and logical &&
        p = m.start() - 1
        while p >= 0 and masked[p].isspace():
            p -= 1
        is_cast = False
        if p >= 0:
            ch = masked[p]
            if ch == '&' or ch.isalnum() or ch in ('_', ']'):
                continue
            if ch == ')':
                # Only unary & if the (...) immediately before & is a C type cast
                d = 1; lp = p - 1
                while lp >= 0 and d:
                    if masked[lp] == ')': d += 1
                    elif masked[lp] == '(': d -= 1
                    lp -= 1
                if d != 0:
                    continue
                lp += 1
                inner = masked[lp + 1:p]
                if not _CAST_INNER.match(inner):
                    continue
                q = lp - 1
                while q >= 0 and masked[q].isspace():
                    q -= 1
                if q >= 0 and (masked[q].isalnum() or masked[q] in ('_', ')', ']')):
                    # Preceded by identifier: only allow keyword like `return (void *)&x`
                    tok = re.search(r'(\w+)$', masked[:q + 1])
                    if not (tok and tok.group(1) == 'return'):
                        continue
                is_cast = True
        # Ignore direct dereference *(&x) or sizeof(&x)
        if not is_cast and p >= 0 and masked[p] == '*':
            continue
        stmt_start = max(masked.rfind(';', 0, m.start()),
                         masked.rfind('{', 0, m.start()),
                         masked.rfind('}', 0, m.start())) + 1
        if re.search(r'\bsizeof\s*\(\s*$', masked[stmt_start:m.start()]):
            continue
        # 1. Stored / assigned: lhs = (optional casts) &name
        pre_m = masked[stmt_start:m.start()]
        pre_b = body[stmt_start:m.start()]
        am = re.search(r'([^=!<>;]+?)(?<![=!<>])=\s*(?:\([^;]*?\)\s*)*$', pre_m)
        if am:
            lhs = pre_b[am.start(1):am.end(1)].strip()
            if lhs:
                verb = 'passed via' if ('.' in lhs or '->' in lhs) else 'stored in'
                return '%s %s' % (verb, lhs)
        # 2. Passed as an argument to a call: callee(..., &name
        d = 0; j = m.start() - 1
        while j >= stmt_start:
            c = masked[j]
            if c == ')':
                d += 1
            elif c == '(':
                if d == 0:
                    cm = re.search(r'(\w+)\s*$', masked[stmt_start:j])
                    if cm and cm.group(1) not in _KW:
                        return 'passed to %s' % cm.group(1)
                    break
                d -= 1
            j -= 1
        # 3. Returned: return ... &name
        if re.match(r'\s*return\b', pre_m):
            return 'returned'
        # 4. Cast or pointer arithmetic: (int)&name + ... / (&name + ...)
        if is_cast or re.match(r'\s*[\+\-]', after):
            return 'cast/offset'
    return None


def _frame_cluster_notes(src_text, fn_name, root=ROOT):
    """detect (1) escaping &<loose *Stack_XX> locals with adjacent loose *Stack_YY locals
    immediately following them in stock frame order, and (2) existing `struct { ... } _cfg_XX`
    blocks whose field address escapes and have adjacent loose *Stack_YY locals right after
    the struct's end (truncated B-1/B-22 wraps).
    Returns a list of factual 1-line notes (empty when no cluster exists)."""
    _, body, masked, fn_open, top_locs, _, nested_offs, struct_blocks = _scan_frame_locals(src_text, root=root)
    if fn_open < 0 or not top_locs:
        return []
    ordered = sorted(top_locs, key=lambda x: -x['off'])
    escapes = {}
    for L in ordered:
        esc = _find_escaped_addr(masked, body, L['name'])
        if esc is not None:
            escapes[L['name']] = esc
    notes = []
    covered = set()
    # 1. Loose &local followed by adjacent loose locals
    for idx, L0 in enumerate(ordered):
        if L0['name'] not in escapes or L0['name'] in covered or L0['size'] is None:
            continue
        cur_end = L0['off'] - L0['size']
        cluster = [L0]
        for Lk in ordered[idx + 1:]:
            if Lk['size'] is None:
                break
            # Stop before an independently address-taken non-struct local (separate frame object)
            if Lk['name'] in escapes and not Lk['is_struct']:
                break
            # Stop if an already-wrapped struct member sits between cur_end and Lk['off']
            if any(Lk['off'] < no <= cur_end for no in nested_offs):
                break
            gap = cur_end - Lk['off']
            if gap < 0 or gap > 4:
                break
            cluster.append(Lk)
            cur_end = Lk['off'] - Lk['size']
        if len(cluster) < 2:
            continue
        for c in cluster:
            covered.add(c['name'])
        n_after = len(cluster) - 1
        tail_desc = (cluster[1]['name'] if n_after == 1
                     else '%s..%s' % (cluster[1]['name'], cluster[-1]['name']))
        notes.append(
            'frame-local cluster: &%s is taken (%s) and %d loose local%s %s sit%s at the addresses '
            'right after it -- fcc lays out/dead-stores loose locals independently, so code that '
            'reads them through that pointer sees garbage. To lay them out as stock does: '
            'frame_struct("%s", "%s", "%s")' % (
                L0['name'], escapes[L0['name']], n_after, '' if n_after == 1 else 's',
                tail_desc, 's' if n_after == 1 else '',
                fn_name, L0['name'], cluster[-1]['name']))
        if len(notes) >= 3:
            return notes
    # 2. Existing `_cfg_XX` struct whose `&_cfg_XX.<field>` escapes and has trailing loose locals right after it
    for sb in struct_blocks:
        if len(notes) >= 3:
            break
        sb_esc = None
        # Prefer the escaping member closest to the struct tail (lowest hex suffix)
        for m in reversed(sb['members']):
            if m['off'] is None:
                continue
            expr = '%s.%s' % (sb['var'], m['name'])
            esc = _find_escaped_addr(masked, body, expr)
            if esc is not None:
                sb_esc = (m['name'], expr, esc)
                break
        if sb_esc is None:
            continue
        cur_end = sb['end_off']
        other_nested = nested_offs - {m['off'] for m in sb['members'] if m['off'] is not None}
        trailing = []
        for Lk in ordered:
            if Lk['off'] > cur_end or Lk['size'] is None:
                continue
            if Lk['name'] in covered:
                break
            if Lk['name'] in escapes and not Lk['is_struct']:
                break
            if any(Lk['off'] < no <= cur_end for no in other_nested):
                break
            gap = cur_end - Lk['off']
            if gap < 0 or gap > 4:
                break
            trailing.append(Lk)
            cur_end = Lk['off'] - Lk['size']
        if not trailing:
            continue
        for c in trailing:
            covered.add(c['name'])
        mname, expr, esc_desc = sb_esc
        n_tr = len(trailing)
        tail_desc = (trailing[0]['name'] if n_tr == 1
                     else '%s..%s' % (trailing[0]['name'], trailing[-1]['name']))
        last_existing = sb['members'][-1]['name']
        notes.append(
            'frame-local cluster: &%s is taken (%s) inside existing struct %s (ends at %s), and '
            '%d loose local%s %s sit%s at the addresses right after it -- fcc lays out/dead-stores '
            'loose locals independently, so code that reads past %s sees garbage. To extend %s '
            'in stock layout: frame_struct("%s", "%s", "%s")' % (
                expr, esc_desc, sb['var'], last_existing, n_tr, '' if n_tr == 1 else 's',
                tail_desc, 's' if n_tr == 1 else '', last_existing, sb['var'],
                fn_name, mname, trailing[-1]['name']))
    return notes


def _annotate_asmdiff_dead_stores(ad, fn_name):
    """if asmdiff reports orig>=4 and rec==0 for write8/write16/write32, prepend a concise
    hint naming dead-store elimination of unaddressed loose locals and frame_struct."""
    hits = []
    for label, o_s, r_s in re.findall(r'\b(write(?:8|16|32))\s+orig=(\d+)\s+rec=(\d+)', ad):
        o, r = int(o_s), int(r_s)
        if o >= 4 and r == 0:
            hits.append('%s orig=%d rec=0' % (label, o))
    if not hits:
        return ad
    return (
        'DEAD-STORED WRITES (%s): stock emits these writes but fcc emitted 0 -- the usual cause '
        'is dead-store elimination of unaddressed loose *Stack_* locals (fcc drops stores to '
        'locals whose address is not taken, even when a neighbor\'s &local is passed out). '
        'Check the frame-local cluster note from read_source("%s") and pack those locals with '
        'frame_struct.\n\n%s' % (', '.join(hits), fn_name, ad))


def _build_frame_struct(src_text, first_local, last_local, root=ROOT):
    """pack top-level Ghidra frame locals between first_local and last_local (inclusive) into ONE
    contiguous C struct in ascending address order (highest hex suffix first), OR extend an
    existing anonymous `struct { ... } _cfg_XX;` block by appending trailing loose locals after
    its end (keeping all existing member declarations and byte offsets unchanged).
    Returns (new_text, report, None) or (None, None, error_msg)."""
    hdr, body, masked, fn_open, top_locs, nested_names, _, struct_blocks = _scan_frame_locals(src_text, root=root)
    if fn_open < 0:
        return None, None, 'could not locate function body'
    by_name = {L['name']: L for L in top_locs}
    fl = (first_local or '').strip(); ll = (last_local or '').strip()
    sb_by_member = {}
    for sb in struct_blocks:
        for mn in sb['member_names']:
            sb_by_member[mn] = sb
    # Extension mode: one endpoint is inside an existing struct block and the other is a trailing loose local
    ext_sb = ext_loose = None
    if fl in sb_by_member and ll in by_name:
        ext_sb, ext_loose = sb_by_member[fl], by_name[ll]
    elif ll in sb_by_member and fl in by_name:
        ext_sb, ext_loose = sb_by_member[ll], by_name[fl]
    if ext_sb is not None:
        if ext_loose['off'] > ext_sb['end_off']:
            return None, None, ('cannot extend %s upward to %s (0x%x sits before %s end 0x%x); '
                                'only trailing loose locals after the struct can be appended'
                                % (ext_sb['var'], ext_loose['name'], ext_loose['off'],
                                   ext_sb['var'], ext_sb['end_off']))
        group = sorted([L for L in top_locs if ext_loose['off'] <= L['off'] <= ext_sb['end_off']],
                       key=lambda x: -x['off'])
        if not group:
            return None, None, 'no trailing loose locals found between %s and %s' % (ext_sb['var'], ext_loose['name'])
        base_off = ext_sb['base_off']
        cur_rel = ext_sb['cur_rel']
        new_fields = []; summary_lines = []
        for L in group:
            if L['size'] is None:
                return None, None, 'unknown size for %s %s%s' % (L['ty'], L['ptr'], L['name'])
            rel = base_off - L['off']
            if rel < cur_rel:
                return None, None, 'overlap at +0x%x: %s overlaps %s ending at +0x%x (needs a union)' % (
                    rel, L['name'], ext_sb['var'], cur_rel)
            if rel > cur_rel:
                gap = rel - cur_rel
                pad_name = '_pad_%02x' % cur_rel
                while pad_name in ext_sb['member_names']:
                    pad_name += '_'
                new_fields.append('    uint8_t %s[%d];  /* +0x%02x */' % (pad_name, gap, cur_rel))
                summary_lines.append('  +0x%02x (%2d B): uint8_t %s[%d]  (gap padding)' % (cur_rel, gap, pad_name, gap))
                cur_rel = rel
            if rel % L['al'] != 0:
                return None, None, 'misaligned member %s (%s, align %d) at +0x%x' % (L['name'], L['ty'], L['al'], rel)
            arr_suf = '[%d]' % L['n'] if L['n'] else ''
            ptr_sp = ' ' if not L['ptr'] else ' ' + L['ptr']
            new_fields.append('    %s%s%s%s;  /* +0x%02x */' % (L['ty'], ptr_sp, L['name'], arr_suf, rel))
            summary_lines.append('  +0x%02x (%2d B): %s%s%s%s' % (rel, L['size'], L['ty'], ptr_sp, L['name'], arr_suf))
            cur_rel = rel + L['size']
        svar = ext_sb['var']
        # Insert new fields right before the closing `}` of ext_sb (preserving all existing fields verbatim)
        # and remove the loose declarations of `group`.
        close_idx = ext_sb['close']
        line_start = body.rfind('\n', 0, close_idx) + 1
        insert_pos = line_start if body[line_start:close_idx].strip() == '' else close_idx
        placeholder = '@@FRAME_STRUCT_EXTEND@@\n'
        ops = [(insert_pos, insert_pos, placeholder)]
        for L in group:
            ops.append((L['start'], L['end'], ''))
        ops.sort(key=lambda x: (x[0], x[1]))
        parts = []; pos = 0
        for a, b_, rep in ops:
            parts.append(body[pos:a])
            parts.append(rep)
            pos = b_
        parts.append(body[pos:])
        b2 = ''.join(parts)
        m2 = _c_mask(b2)
        names_set = {L['name'] for L in group}
        rx_ref = re.compile(r'(?<!->)(?<![.\w])(%s)\b' % '|'.join(re.escape(nm) for nm in sorted(names_set, key=len, reverse=True)))
        edits = []
        for rm in rx_ref.finditer(m2):
            nm = rm.group(1)
            if b2[rm.start():rm.end()] == nm:
                edits.append((rm.start(), rm.end(), '%s.%s' % (svar, nm)))
        for a, b_, repl in reversed(edits):
            b2 = b2[:a] + repl + b2[b_:]
        append_block = '\n'.join(new_fields) + '\n'
        b2 = b2.replace(placeholder, append_block, 1)
        report = (
            'extended existing struct %s (kept %d existing fields unchanged at +0x00..+0x%x; '
            'appended %d locals %s..%s to 0x%x bytes, %d references rewritten):\n%s\n'
            '--- appended fields ---\n%s'
            % (svar, len(ext_sb['members']), ext_sb['cur_rel'], len(group),
               group[0]['name'], group[-1]['name'], cur_rel, len(edits),
               '\n'.join(summary_lines), append_block.rstrip())
        )
        return hdr + b2, report, None
    for want in (fl, ll):
        if want not in by_name:
            if want in nested_names:
                return None, None, '%s is already inside an existing struct block (do not re-wrap it)' % want
            avail = ', '.join(L['name'] for L in sorted(top_locs, key=lambda x: -x['off']))
            return None, None, 'top-level frame local %r not found (available, highest suffix first: %s)' % (
                want, avail or 'none')
    hi_off = max(by_name[fl]['off'], by_name[ll]['off'])
    lo_off = min(by_name[fl]['off'], by_name[ll]['off'])
    group = sorted([L for L in top_locs if lo_off <= L['off'] <= hi_off], key=lambda x: -x['off'])
    if len(group) < 2:
        return None, None, 'range %s..%s matched fewer than 2 locals' % (fl, ll)
    base_off = group[0]['off']
    fields = []; summary_lines = []; cur_rel = 0
    for L in group:
        if L['size'] is None:
            return None, None, 'unknown size for %s %s%s' % (L['ty'], L['ptr'], L['name'])
        rel = base_off - L['off']
        if rel < cur_rel:
            return None, None, 'overlap at +0x%x: %s overlaps previous field ending at +0x%x (needs a union)' % (
                rel, L['name'], cur_rel)
        if rel > cur_rel:
            gap = rel - cur_rel
            pad_name = '_pad_%02x' % cur_rel
            fields.append('    uint8_t %s[%d];  /* +0x%02x */' % (pad_name, gap, cur_rel))
            summary_lines.append('  +0x%02x (%2d B): uint8_t %s[%d]  (gap padding)' % (cur_rel, gap, pad_name, gap))
            cur_rel = rel
        if rel % L['al'] != 0:
            return None, None, 'misaligned member %s (%s, align %d) at +0x%x' % (L['name'], L['ty'], L['al'], rel)
        arr_suf = '[%d]' % L['n'] if L['n'] else ''
        ptr_sp = ' ' if not L['ptr'] else ' ' + L['ptr']
        fields.append('    %s%s%s%s;  /* +0x%02x */' % (L['ty'], ptr_sp, L['name'], arr_suf, rel))
        summary_lines.append('  +0x%02x (%2d B): %s%s%s%s' % (rel, L['size'], L['ty'], ptr_sp, L['name'], arr_suf))
        cur_rel = rel + L['size']
    end_off = base_off - cur_rel
    svar = '_cfg_%x' % base_off
    sfx = 2
    while re.search(r'\b%s\b' % re.escape(svar), masked):
        svar = '_cfg_%x_%d' % (base_off, sfx); sfx += 1
    decl_block = (
        '  struct {   /* stock frame layout: SP-0x%x .. SP-0x%x (0x%x bytes) */\n%s\n  } %s;\n'
        % (base_off, end_off, cur_rel, '\n'.join(fields), svar)
    )
    # Remove the declarations of locals in `group`, placing a marker at the first removed declaration.
    placeholder = '@@FRAME_STRUCT_DECL@@\n'
    group_by_pos = sorted(group, key=lambda x: x['start'])
    parts = []; pos = 0
    for idx_g, L in enumerate(group_by_pos):
        parts.append(body[pos:L['start']])
        if idx_g == 0:
            parts.append(placeholder)
        pos = L['end']
    parts.append(body[pos:])
    b2 = ''.join(parts)
    m2 = _c_mask(b2)
    names_set = {L['name'] for L in group}
    rx_ref = re.compile(r'(?<!->)(?<![.\w])(%s)\b' % '|'.join(re.escape(nm) for nm in sorted(names_set, key=len, reverse=True)))
    edits = []
    for rm in rx_ref.finditer(m2):
        nm = rm.group(1)
        if b2[rm.start():rm.end()] == nm:
            edits.append((rm.start(), rm.end(), '%s.%s' % (svar, nm)))
    for a, b_, repl in reversed(edits):
        b2 = b2[:a] + repl + b2[b_:]
    b2 = b2.replace(placeholder, decl_block, 1)
    report = (
        'struct %s (%s..%s, %d locals, 0x%x bytes, %d references rewritten):\n%s\n'
        '--- declaration ---\n%s'
        % (svar, group[0]['name'], group[-1]['name'], len(group), cur_rel, len(edits),
           '\n'.join(summary_lines), decl_block.rstrip())
    )
    return hdr + b2, report, None

def stock_va(fn):
    p = src_path(fn)
    if not p: return None
    with open(p, errors='replace') as fh:
        m = re.search(r'@k10d \S+ @ 0x([0-9a-f]+)', fh.read())
    return int(m.group(1), 16) if m else None

class _CenteredMatcher(difflib.SequenceMatcher):
    """SequenceMatcher that breaks equal-length ties by smallest |cand - stock| index shift
    instead of leftmost, so repetitive call loops do not phase-shift to an earlier iteration."""
    def __init__(self, a, b, lo_s, lo_c):
        super().__init__(None, a, b, autojunk=False)
        self._lo_s = lo_s
        self._lo_c = lo_c

    def find_longest_match(self, alo=0, ahi=None, blo=0, bhi=None):
        a, b, b2j = self.a, self.b, self.b2j
        if ahi is None: ahi = len(a)
        if bhi is None: bhi = len(b)
        besti, bestj, bestsize = alo, blo, 0
        bestshift = 1 << 30
        j2len = {}
        nothing = []
        lo_s, lo_c = self._lo_s, self._lo_c
        for i in range(alo, ahi):
            newj2len = {}
            for j in b2j.get(a[i], nothing):
                if j < blo: continue
                if j >= bhi: break
                k = newj2len[j] = j2len.get(j - 1, 0) + 1
                if k >= bestsize:
                    si = i - k + 1; sj = j - k + 1
                    shift = abs((lo_c + sj) - (lo_s + si))
                    if k > bestsize or shift < bestshift:
                        besti, bestj, bestsize, bestshift = si, sj, k, shift
            j2len = newj2len
        return difflib.Match(besti, bestj, bestsize)

def call_constant_notes(path):
    """check_all_call_constants on one C file: constant first arguments that differ from stock's r4 at the
    same calls (wrong delay-slot constants: the kernel-delay bugs of 4720652b / b776b0ed). [] when clean."""
    try:
        r = subprocess.run(['python3', os.path.join(HERE, 'check_all_call_constants.py'), '--files', path],
                           capture_output=True, text=True, timeout=120)
    except Exception:
        return []
    rows = [l for l in r.stdout.splitlines() if l.startswith(('VALUES', 'PLACES'))]
    if not rows: return []
    return (['CALL CONSTANTS vs STOCK (constant first arguments that differ from stock r4 at the same calls; '
             'VALUES = a constant stock does not pass there, PLACES = the same constants on different calls; '
             'a stock VAR may only be a value the checker could not follow -- confirm in stock_disasm):'] +
            ['  ' + ' '.join(l.split()) for l in rows[:12]])

def touched_code(touched):
    """{function: its machine code in the current candidate build} for the touched C files, or None when a
    touched file is not a single function's C (a header can change any caller's code)"""
    names = []
    for f in touched:
        if not (f.startswith('cpu/src/') and f.endswith('.c')): return None
        names.append(os.path.basename(f)[:-2])
    if not names or not (os.path.exists(CAND_BIN) and os.path.exists(MAP_LIVE)): return None
    syms = sorted((int(m.group(1), 16), m.group(2)) for m in re.finditer(
        r'^\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+_(\w+)\s*$', open(MAP_LIVE, encoding='latin-1').read(), re.M))
    at = {n: k for k, (a, n) in enumerate(syms)}
    img = open(CAND_BIN, 'rb').read(); out = {}
    for n in names:
        if n not in at: return None
        k = at[n]; a = syms[k][0]; e = syms[k + 1][0] if k + 1 < len(syms) else a + 0x400
        e = min(e, a + 0x4000)
        out[n] = img[a - 0x10000000:e - 0x10000000]
    return out

class Session:
    def __init__(self, case):
        self.case = case; self.touched = set(); self.changed_protos = set(); self.submitted = None; self.notes = []
        self._first_div_cache = {}; self.last_try_info = None

    def _edit_sig(self):
        """hash of current contents of all touched files, to detect whether edits changed since try_fix"""
        h = hashlib.sha1()
        for rel in sorted(self.touched):
            h.update(rel.encode('utf-8') + b'\0')
            p = os.path.join(ROOT, rel)
            if os.path.isfile(p):
                with open(p, 'rb') as fh:
                    h.update(fh.read())
            h.update(b'\0')
        return h.hexdigest()

    def _has_net_diff(self):
        """True if at least one touched file currently differs from git HEAD"""
        if not self.touched:
            return False
        rc, out = sh(['git', 'diff', 'HEAD', '--', *sorted(self.touched)], cwd=ROOT)
        if rc != 0:
            return True
        return bool(out.strip())

    def _try_fix_blocks_submit(self):
        """return a refusal reason if current edits match a try_fix that showed no effect, regression, or crash"""
        info = self.last_try_info
        if not info or info.get('sig') != self._edit_sig():
            return None
        if info.get('verdict') in ('unchanged', 'worse', 'crashed', 'build_failed'):
            return info.get('reason') or info['verdict']
        return None

    def _check_ctx(self, context):
        ok = set(self._seq('stock')) | set(self._seq('candidate'))
        if context in ok: return None
        return ('unknown context %r. Contexts are task ids (t2, t13, ...) or irqNN -- a call is addressed by '
                'context + index separately. Valid: %s' % (context, ', '.join(sorted(ok)[:60])))

    _ARITY_CACHE = {}

    def _stock_arity_masks(self):
        """map stock function VA -> bitmask of read arg regs (bit 0=r4 .. bit 3=r7) from <stock>.arity"""
        st = self.case.get('stock') or ''
        ar = (st[:-4] + '.arity') if st.endswith('.etr') else ''
        if not ar or not os.path.exists(ar):
            return None
        key = (ar, os.path.getmtime(ar))
        if key not in Session._ARITY_CACHE:
            masks = {}
            with open(ar, errors='replace') as fh:
                for line in fh:
                    p = line.split()
                    if len(p) >= 3:
                        try:
                            masks[int(p[0], 16)] = int(p[2], 16)
                        except ValueError:
                            pass
            Session._ARITY_CACHE[key] = masks
        return Session._ARITY_CACHE[key]

    def _first_live_arg_diff(self, context, lines=20):
        """scan matched calls in `context` for the first differing live r4..r7 argument (using stock .arity).
        Returns (idx, formatted_report) or (None, None) when no live arg diverges (or arity is missing)."""
        masks = self._stock_arity_masks()
        if not masks:
            return None, None
        S_all = self._seq('stock'); C_all = self._seq('candidate')
        s = S_all.get(context) or []; c = C_all.get(context) or []
        n = min(len(s), len(c))
        if not n:
            return None, None
        self._M = maps_for(self.case.get('cand_map'))
        all_pages = set()
        for d_ in (S_all, C_all):
            for seq_ in d_.values():
                for e_ in seq_:
                    for pg in e_[2][9]:
                        if pg:
                            all_pages.add(pg)
        def is_ram(v):
            return 0x80000000 <= v < 0x90000000 or 0x6a000000 <= v < 0x6a100000
        def argkey(v, cand):
            if any(pg - 0x4000 <= v < pg + 0x8000 for pg in all_pages):
                return 'stk'
            if 0x10000000 <= v < 0x11000000:
                f_, _ = self._M.fn(v, cand)
                return ('fn', f_) if f_ is not None else v
            return v
        # Collect candidate differing (call_idx, reg_idx, vs, vc, both_ram) up to first non-RAM diff
        cands = []
        req_s = []; req_c = []
        for i in range(n):
            if s[i][0] != c[i][0]:
                break
            fn = s[i][0]
            if fn is None:
                continue
            mask = masks.get(fn, 0)
            if not mask:
                continue
            rs, rc = s[i][2], c[i][2]
            for j in range(4):
                if not (mask & (1 << j)):
                    continue
                vs, vc = rs[5 + j], rc[5 + j]
                if vs == vc or argkey(vs, False) == argkey(vc, True):
                    continue
                both = is_ram(vs) and is_ram(vc)
                cands.append((i, j, vs, vc, both))
                if both:
                    req_s.append((s[i][3], vs)); req_c.append((c[i][3], vc))
                if not both or len(cands) >= 24:
                    break
            if cands and (not cands[-1][4] or len(cands) >= 24):
                break
        if not cands:
            return None, None
        same = {}
        if req_s:
            try:
                import memreplay
                ss = memreplay.snapshots(self.case['stock'], req_s)
                sc = memreplay.snapshots(self.case['cand'], req_c)
                for (ps, vs), (pc, vc) in zip(req_s, req_c):
                    same[(ps, pc, vs, vc)] = memreplay.same_object(
                        ss[(ps, vs)], sc[(pc, vc)],
                        lambda v: argkey(v, False), lambda v: argkey(v, True))
            except Exception:
                pass
        first_i = None
        for i, j, vs, vc, both in cands:
            if both and same.get((s[i][3], c[i][3], vs, vc)):
                continue
            first_i = i
            break
        if first_i is None:
            return None, None
        # Format surrounding window around first_i, listing every live differing arg on each call
        lo = max(0, first_i - min(8, lines // 2))
        hi = min(n, lo + max(10, min(lines, 40)))
        d0 = s[first_i][1]
        par = next((p for p in range(first_i - 1, max(-1, first_i - 20000), -1) if s[p][1] < d0), None)
        par_note = ''
        if par is not None:
            pfn = self._M.name.get(s[par][0], '?') if s[par][0] is not None else '?'
            par_note = ' (parent call #%d %s %s)' % (par, pfn, source_banner(pfn))
        out = [
            'context %s: call names and r4 match across all %d calls, but live r4..r7 ARGUMENTS (from stock arity) diverge starting at call #%d%s:'
            % (context, n, first_i, par_note),
            '([C]=editable C in cpu/src, [asm]=assembly/stock; use align / compare_call on #%d%s)'
            % (par if par is not None else first_i, '' if par is None else ' or #%d' % first_i),
        ]
        for i in range(lo, hi):
            fn = s[i][0]
            mask = masks.get(fn, 0) if fn is not None else 0
            rs, rc = s[i][2], c[i][2]
            diffs = []
            for j in range(4):
                if not (mask & (1 << j)):
                    continue
                vs, vc = rs[5 + j], rc[5 + j]
                if vs != vc and argkey(vs, False) != argkey(vc, True):
                    diffs.append('r%d: S=0x%x C=0x%x' % (4 + j, vs, vc))
            mark = '>>' if i == first_i else ('!=' if diffs else '  ')
            out.append('%s S %s' % (mark, self._row('stock', i, s[i])))
            if diffs or i == first_i:
                out.append('%s C %s' % (mark, self._row('candidate', i, c[i])))
                out.append('     DIFF: %s' % '; '.join(diffs))
        return first_i, '\n'.join(out)[:12000]

    def _live_arg_divs(self, ctxs=None, cand_path=None, cand_map=None):
        """batch-scan `ctxs` (or all shared t* task contexts) for their first live r4..r7 arg
        divergence index against stock. Returns {ctx: first_idx_or_None}. Non-fatal if traces
        or .arity are unavailable."""
        masks = self._stock_arity_masks()
        if not masks:
            return {}
        cp = cand_path or self.case.get('cand')
        cm = cand_map if cand_map is not None else self.case.get('cand_map')
        sp = self.case.get('stock')
        if not (sp and cp and os.path.exists(sp) and os.path.exists(cp)):
            return {}
        saved_cand, saved_map = self.case.get('cand'), self.case.get('cand_map')
        try:
            self.case['cand'] = cp
            self.case['cand_map'] = cm
            S_all = self._seq('stock'); C_all = self._seq('candidate')
            m_obj = maps_for(cm)
            if ctxs is None:
                ctxs = sorted(c for c in S_all if c.startswith('t') and c in C_all)
            all_pages = set()
            for d_ in (S_all, C_all):
                for seq_ in d_.values():
                    for e_ in seq_:
                        for pg in e_[2][9]:
                            if pg:
                                all_pages.add(pg)
            def is_ram(v):
                return 0x80000000 <= v < 0x90000000 or 0x6a000000 <= v < 0x6a100000
            def argkey(v, cand):
                if any(pg - 0x4000 <= v < pg + 0x8000 for pg in all_pages):
                    return 'stk'
                if 0x10000000 <= v < 0x11000000:
                    f_, _ = m_obj.fn(v, cand)
                    return ('fn', f_) if f_ is not None else v
                return v
            out = {}
            for ctx in ctxs:
                s = S_all.get(ctx) or []; c = C_all.get(ctx) or []
                n = min(len(s), len(c))
                if not n:
                    out[ctx] = None; continue
                cands = []; req_s = []; req_c = []
                for i in range(n):
                    if s[i][0] != c[i][0]:
                        break
                    fn = s[i][0]
                    if fn is None:
                        continue
                    mask = masks.get(fn, 0)
                    if not mask:
                        continue
                    rs, rc = s[i][2], c[i][2]
                    for j in range(4):
                        if not (mask & (1 << j)):
                            continue
                        vs, vc = rs[5 + j], rc[5 + j]
                        if vs == vc or argkey(vs, False) == argkey(vc, True):
                            continue
                        both = is_ram(vs) and is_ram(vc)
                        cands.append((i, j, vs, vc, both))
                        if both:
                            req_s.append((s[i][3], vs)); req_c.append((c[i][3], vc))
                        if not both or len(cands) >= 24:
                            break
                    if cands and (not cands[-1][4] or len(cands) >= 24):
                        break
                if not cands:
                    out[ctx] = None; continue
                same = {}
                if req_s:
                    try:
                        import memreplay
                        ss = memreplay.snapshots(sp, req_s)
                        sc = memreplay.snapshots(cp, req_c)
                        for (ps, vs), (pc, vc) in zip(req_s, req_c):
                            same[(ps, pc, vs, vc)] = memreplay.same_object(
                                ss[(ps, vs)], sc[(pc, vc)],
                                lambda v: argkey(v, False), lambda v: argkey(v, True))
                    except Exception:
                        pass
                first_i = None
                for i, j, vs, vc, both in cands:
                    if both and same.get((s[i][3], c[i][3], vs, vc)):
                        continue
                    first_i = i; break
                out[ctx] = first_i
            return out
        except Exception:
            return {}
        finally:
            self.case['cand'] = saved_cand
            self.case['cand_map'] = saved_map

    def t_diff_detail(self, context, lines=20):
        bad = self._check_ctx(context)
        if bad: return bad
        n = max(1, min(int(lines), 40))
        rc, d = sh(['python3', os.path.join(HERE, 'etr.py'), 'diff', self.case['stock'], self.case['cand'], '--ctx', str(n), '--deref', '--timing'], env=etr_env(self.case), timeout=3600)
        blk = context_block(d, context)
        if blk:
            return blk[:12000]
        s = self._seq('stock').get(context) or []
        c = self._seq('candidate').get(context) or []
        if not s and not c:
            return 'context %s is absent from both traces' % context
        if not s:
            return 'context %s is absent from stock (candidate has %d calls)' % (context, len(c))
        if not c:
            return 'context %s is absent from candidate (stock has %d calls)' % (context, len(s))
        # Call names and r4 matched; check live r4..r7 arguments (fast, cached) before checking stores
        idx, arg_rep = self._first_live_arg_diff(context, n)
        if arg_rep:
            return arg_rep
        has_arity = self._stock_arity_masks() is not None
        rc2, fd = sh(['python3', os.path.join(HERE, 'etr.py'), 'fdiff', self.case['stock'], self.case['cand'], '--task', context], env=etr_env(self.case), timeout=3600)
        if rc2 == 0 and 'first STORE divergence' in fd:
            checked = 'call names and live r4..r7 arguments' if has_arity else 'call names and r4'
            return ('context %s: %s match across %d calls, but NON-STACK STORES diverge:\n%s\n'
                    'Use compare_call(%r, <call_index>) to inspect the differing stores.'
                    % (context, checked, min(len(s), len(c)), fd.strip(), context))[:12000]
        checked = 'call names, live r4..r7 arguments, and non-stack stores' if has_arity else 'call names, r4, and non-stack stores (stock .arity unavailable: r5..r7 unchecked)'
        return 'context %s: all %d calls match in %s (not absent).' % (context, min(len(s), len(c)), checked)

    SEQ = {}        # (trace path, mtime) -> {ctx: [(fn, depth, record, pos, token)]}: decoded once per trace
    RETS = {}       # same key -> {ctx: [position of each _seq call's RET, None while it never returned]}
    MARKS = {}      # same key -> [(pos, token)] of a CALL every ~MARK records, any context: resume points
    FRAMEPOS = {}   # same key -> {screen number: position of its FRAME record} (traces captured with frames)
    MARK = 200000

    def _ck(self, side):
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        return (tr, os.path.getmtime(tr))

    def _seq(self, side):
        """every context's calls in the SAME numbering as `etr.py diff`: candidate calls into
        transparent thunks (syscall traps, fcc runtime __divi/...) are not counted, because stock does
        that work inline. calls / effects / align all index with this, so 'call #N' means one call."""
        import etr
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        ck = (tr, os.path.getmtime(tr))
        if ck in Session.SEQ: return Session.SEQ[ck]
        # on disk too: a hot reload re-execs the harness, and decoding a trace again costs ~30s
        import pickle, inspect
        # the stock side names functions from the stock catalog, not the candidate's link map: keying it by
        # the map (a new one every try_fix) re-decoded the unchanged stock trace on every try (~50 s)
        mp = (self.case.get('cand_map') or '') if side != 'stock' else ''
        key = '|'.join(map(str, (tr, ck[1], os.path.getsize(tr), side, mp, os.path.getmtime(mp) if os.path.exists(mp) else 0,
                                 Session.MARK, inspect.getsource(Session._seq))))
        cache = os.path.join(WORK, 'seqcache', hashlib.sha1(key.encode()).hexdigest()[:20] + '.pkl')
        if os.path.exists(cache):
            try:
                with open(cache, 'rb') as fh: Session.SEQ[ck], Session.RETS[ck], Session.MARKS[ck], Session.FRAMEPOS[ck] = pickle.load(fh)
                return Session.SEQ[ck]
            except Exception: pass
        cand = side != 'stock'; M = maps_for(self.case.get('cand_map')); per = {}; depth = {}; skip = {}
        rets = {}; opened = {}; marks = []; fpos = {}
        for pos, tok, r in etr.decode_from(tr, tokens=True):
            ctx = r[1]
            if r[2] == 0x27: fpos[r[3]] = pos
            elif r[2] == 0x20:
                if not marks or pos >= marks[-1][0] + Session.MARK: marks.append((pos, tok))
                st = skip.setdefault(ctx, []); op = opened.setdefault(ctx, [])
                if r[3] in M.traps: st.append(True); op.append(None); continue
                st.append(False)
                f, _ = M.fn(r[3], cand)
                lst = per.setdefault(ctx, [])
                op.append(len(lst)); rets.setdefault(ctx, []).append(None)
                lst.append((f, depth.get(ctx, 0), r, pos, tok))
                depth[ctx] = depth.get(ctx, 0) + 1
            elif r[2] == 0x21:
                st = skip.get(ctx) or [False]
                if not st.pop(): depth[ctx] = max(0, depth.get(ctx, 0) - 1)
                op = opened.get(ctx)
                if op:
                    j = op.pop()
                    if j is not None: rets[ctx][j] = pos
        Session.SEQ[ck] = per; Session.RETS[ck] = rets; Session.MARKS[ck] = marks; Session.FRAMEPOS[ck] = fpos
        try:
            os.makedirs(os.path.dirname(cache), exist_ok=True)
            for old in sorted(glob.glob(os.path.join(os.path.dirname(cache), '*.pkl')), key=os.path.getmtime)[:-6]:
                os.remove(old)                                   # keep the few newest traces' caches
            with open(cache + '.tmp', 'wb') as fh: pickle.dump((per, rets, marks, fpos), fh, protocol=pickle.HIGHEST_PROTOCOL)
            os.replace(cache + '.tmp', cache)
        except OSError: pass
        return per

    def _open_idx(self, side, ctx, pos):
        """index (calls / effects numbering) of the innermost call of a context still open at record #pos:
        the latest-started one that had not returned yet; None before the context's first call"""
        import bisect
        seq = self._seq(side).get(ctx) or []; rets = Session.RETS[self._ck(side)].get(ctx) or []
        j = bisect.bisect_left(seq, pos, key=lambda x: x[3]) - 1
        while j >= 0:
            if rets[j] is None or rets[j] > pos: return j
            j -= 1
        return None

    def _open_call(self, side, ctx, pos):
        """the innermost call of a context still open at record #pos, as a target address"""
        j = self._open_idx(side, ctx, pos)
        return None if j is None else self._seq(side)[ctx][j][2][3]

    def _from(self, side, entry=None):
        """(pos, record) from a _seq entry's call onwards (the whole trace when entry is None): the decoder
        resumes AT that call, so a tool about one call never reads the trace before it"""
        import etr
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        for pos, _t, r in etr.decode_from(tr, entry[4] if entry else None):
            yield pos, r

    def _row(self, side, j, e):
        import etr
        self._M = maps_for(self.case.get('cand_map'))
        f, d, r = e[:3]
        fn_name = self._M.name.get(f) if f is not None else None
        return '#%-6d %10d %-5s %s%s' % (j, r[0], source_tag(fn_name), '  ' * min(d, 30), etr.fmt(self._M, r, side != 'stock'))

    def t_calls(self, side, context, start=0, count=30):
        seq = self._seq(side).get(context)
        if not seq: return 'no calls in context %s on the %s side' % (context, side)
        start = max(0, int(start)); req = int(count); n = min(req, 60)
        rows = seq[start:start + n]
        foot = ('\n(count=%d clamped to 60; showing #%d..#%d of %d total calls)' % (req, start, start + len(rows) - 1, len(seq))
                if req > 60 and rows else '')
        return ('#index (same numbering as diff_detail; %d total calls; [C]=editable C in cpu/src, [asm]=assembly/stock)  icount  call (indent = call depth)\n' % len(seq) +
                '\n'.join(self._row(side, start + i, e) for i, e in enumerate(rows)) + foot)[:8000]

    def t_find_calls(self, side, context, pattern='', around_icount=0, count=30):
        """locate calls in a context by function-name regex/substring and/or nearest icount"""
        import bisect
        bad = self._check_ctx(context)
        if bad: return bad
        seq = self._seq(side).get(context) or []
        if not seq: return 'no calls in context %s on the %s side' % (context, side)
        self._M = maps_for(self.case.get('cand_map'))
        cap = max(1, min(int(count), 60))
        ic = int(around_icount or 0)
        rx = None
        if pattern:
            try: rx = re.compile(pattern, re.I)
            except re.error: rx = re.compile(re.escape(pattern), re.I)
        if rx is None and ic <= 0:
            return ('provide pattern and/or around_icount (%s has %d calls on %s, icount %d..%d)'
                    % (context, len(seq), side, seq[0][2][0], seq[-1][2][0]))
        def fn_name(e):
            return self._M.name.get(e[0], '0x%x' % e[0]) if e[0] is not None else '0x%x' % e[2][3]
        if rx is None:
            pos = bisect.bisect_left(seq, ic, key=lambda e: e[2][0])
            lo = max(0, min(pos - cap // 2, len(seq) - cap))
            idxs = list(range(lo, min(len(seq), lo + cap)))
            hdr = '#index (around icount %d; %d total calls in %s; [C]=editable C in cpu/src, [asm]=assembly/stock)' % (ic, len(seq), context)
            foot = ''
        else:
            hits = [j for j, e in enumerate(seq) if rx.search(fn_name(e))]
            if not hits:
                return 'no calls matching %r in %s on %s (%d total calls)' % (pattern, context, side, len(seq))
            if ic > 0:
                nearest = sorted(hits, key=lambda j: abs(seq[j][2][0] - ic))[:cap]
                idxs = sorted(nearest)
                hdr = '#index (%d matches for %r in %s; showing %d closest to icount %d; [C]=editable C in cpu/src, [asm]=assembly/stock)' % (len(hits), pattern, context, len(idxs), ic)
                foot = ''
            else:
                idxs = hits[:cap]
                hdr = '#index (%d matches for %r in %s; showing first %d; [C]=editable C in cpu/src, [asm]=assembly/stock)' % (len(hits), pattern, context, len(idxs))
                foot = ('\n(%d more matches; pass around_icount=N to focus near an icount)' % (len(hits) - len(idxs))
                        if len(hits) > len(idxs) else '')
        return (hdr + '\n' + '\n'.join(self._row(side, j, seq[j]) for j in idxs) + foot)[:8000]

    def t_effects(self, side, context, call_index, max_records=80, before=0):
        import etr, collections
        bad = self._check_ctx(context)
        if bad: return bad
        seq = self._seq(side).get(context) or []
        if not 0 <= int(call_index) < len(seq): return 'no call #%s in %s (it has %d)' % (call_index, context, len(seq))
        pos0 = seq[int(call_index)][3]     # the exact record: icounts repeat within a 64K-instruction window
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        self._M = maps_for(self.case.get('cand_map'))
        out = []; on = False; prev = collections.deque(maxlen=max(0, int(before)))
        for pos, r in self._from(side, seq[max(0, int(call_index) - max(0, int(before)))]):
            if r[1] != context: continue
            if not on and pos == pos0:
                on = True
                if on and prev:
                    out += ['%10d %s' % (q[0], etr.fmt(self._M, q, side != 'stock')) for q in prev]
                    out.append('---- call #%s ----' % call_index)
            if not on:
                if before: prev.append(r)
                continue
            if r[2] == 0x25: continue          # r8-r11 snapshots: clobber_check reads them
            out.append('%10d %s' % (r[0], etr.fmt(self._M, r, side != 'stock')))
            if len(out) >= int(max_records): break
        return '\n'.join(out) or 'no such call'

    def _first_div(self, context, s, c):
        """first call index where stock and candidate differ in function"""
        if context not in self._first_div_cache:
            self._first_div_cache[context] = next(
                (i for i, (se, ce) in enumerate(zip(s, c)) if se[0] != ce[0]),
                min(len(s), len(c)),
            )
        return self._first_div_cache[context]

    def _anchors(self):
        """[(stock icount, candidate icount)] of the same moment on both sides: the start, and each screen
        both runs captured (screen n is the same UI state in both -- frames compare as a sequence)"""
        if getattr(self, '_anch', None) is not None: return self._anch
        import frames as FR
        a = [(0, 0)]
        try:
            fs, fc = FR.load(self.case['stock'] + '.frames'), FR.load(self.case['cand'] + '.frames')
            a += [(x[1], y[1]) for x, y in zip(fs, fc)]
        except Exception:
            pass
        self._anch = sorted(a)
        return self._anch

    def _cand_center(self, context, s, c, k):
        """the candidate call index at the moment matching stock call #k of a context (index k itself
        when there are no screen anchors)"""
        import bisect
        anch = self._anchors()
        if len(anch) < 2 or not (0 <= k < len(s)) or not c: return k
        ic = s[k][2][0]
        xs = [p[0] for p in anch]
        i = bisect.bisect_right(xs, ic) - 1
        if i + 1 < len(anch) and anch[i + 1][0] > anch[i][0]:
            (s0, c0), (s1, c1) = anch[i], anch[i + 1]
            cic = c0 + (ic - s0) * (c1 - c0) / (s1 - s0)
        else:
            cic = anch[i][1] + (ic - anch[i][0])
        cics = getattr(self, '_cics', {}).get(context)
        if cics is None:
            cics = [e[2][0] for e in c]
            self._cics = dict(getattr(self, '_cics', {}), **{context: cics})
        return min(len(c) - 1, bisect.bisect_left(cics, cic))

    def _pairs(self, context, k):
        """(stock idx | None, cand idx | None) pairs around stock call #k, aligned by function"""
        s = self._seq('stock').get(context) or []; c = self._seq('candidate').get(context) or []
        W = 400
        lo_s, hi_s = max(0, k - W), min(len(s), k + W)
        first_div = self._first_div(context, s, c)
        pre_hi = min(hi_s, first_div)
        pairs = [(i, i) for i in range(lo_s, pre_hi)] if lo_s < pre_hi else []
        if pre_hi >= hi_s:
            if pre_hi == len(s) < len(c):
                pairs += [(None, j) for j in range(pre_hi, min(len(c), k + W))]
            return s, c, pairs
        tail_lo_s = max(lo_s, first_div)
        # centre the candidate window on the MOMENT that corresponds to stock call #k, not on index k:
        # the candidate drifts thousands of calls (run 25: screen 11's text was drawn at stock t2 #113750 and
        # candidate t2 #~109300, so every stock call of that draw had "no candidate counterpart")
        ck = self._cand_center(context, s, c, k)
        lo_c = max(first_div, ck - 3 * W)
        hi_c = min(len(c), ck + 3 * W)
        a = [e[0] for e in s[tail_lo_s:hi_s]]; b = [e[0] for e in c[lo_c:hi_c]]
        sm = _CenteredMatcher(a, b, tail_lo_s, lo_c)
        for op, i1, i2, j1, j2 in sm.get_opcodes():
            if op == 'equal':
                pairs += [(tail_lo_s + i1 + t, lo_c + j1 + t) for t in range(i2 - i1)]
            else:
                pairs += [(tail_lo_s + i, None) for i in range(i1, i2)] + [(None, lo_c + j) for j in range(j1, j2)]
        return s, c, pairs

    def t_align(self, context, stock_index, count=20):
        """stock calls around stock_index next to the candidate calls the sequences align them with
        (by function, difflib over a window): where the candidate skipped, added or reordered a call.
        Arguments that differ are listed with their difference (cand - stock), computed, not guessed."""
        k = int(stock_index); s, c, pairs = self._pairs(context, k)
        at = next((n for n, (x, _) in enumerate(pairs) if x == k), None)
        if at is None: return 'stock call #%d not in context %s' % (k, context)
        half = max(2, int(count) // 2); out = ['stock #  |  cand #  (a "-" side = that call has no counterpart there; [C]=editable C in cpu/src, [asm]=assembly/stock)']
        for x, y in pairs[max(0, at - half):at + half]:
            mark = '>>' if x == k else '  '
            out.append('%s S %s' % (mark, self._row('stock', x, s[x]) if x is not None else '-'))
            out.append('%s C %s' % (mark, self._row('candidate', y, c[y]) if y is not None else '-'))
            if x is not None and y is not None:
                d = ['r%d: cand-stock = %s0x%x' % (4 + j, '-' if cv < sv else '+', abs(cv - sv))
                     for j, (sv, cv) in enumerate(zip(s[x][2][5:9], c[y][2][5:9])) if sv != cv and j == 0]
                if d: out.append('     %s' % '; '.join(d))
        return '\n'.join(out)[:9000]

    def _own(self, side, context, entry, cap=300):
        """a call's OWN loads/stores (nested calls shown as one line, their effects excluded), in order"""
        import etr
        self._M = maps_for(self.case.get('cand_map'))
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        pos0 = entry[3]; pages = entry[2][9]
        in_stk = lambda a: any(p and p - 0x4000 <= a < p + 0x8000 for p in pages)
        on = False; depth = 0; out = []
        for pos, r in self._from(side, entry):
            if r[1] != context: continue
            if not on:
                on = pos == pos0
                continue
            if r[2] == 0x20:
                if depth == 0:
                    fva, _ = self._M.fn(r[3], side != 'stock')
                    out.append(['CALL', fva, self._M.name.get(fva, '0x%x' % r[3]), None, r[5:9], r[9]])
                depth += 1
            elif r[2] == 0x21:
                if depth == 0: out.append(('RET', None, r[4], None)); break
                depth -= 1
                if depth == 0 and out and out[-1][0] == 'CALL':      # what the nested call returned (branches read it)
                    out[-1][3] = r[4]
            elif r[2] < 0x20 and depth == 0:
                k = ('ST' if r[2] & 0x10 else 'LD') + str((r[2] & 0xf) * 8)
                v = r[4]
                if 0x10000000 <= v < 0x10c00000:        # a code pointer: compare by function (relocated code)
                    f, off = self._M.fn(v, side != 'stock')
                    if f is not None: v = '&%s+0x%x' % (self._M.name.get(f, hex(f)), off) if off else '&' + self._M.name.get(f, hex(f))
                out.append((k, 'stk' if in_stk(r[3]) else r[3], v, r[3], pos))
            if len(out) >= cap: break
        return out

    def t_compare_call(self, context, stock_index, include_stack=False):
        """stock call #stock_index and its aligned candidate call, side by side: each one's OWN loads and
        stores in order (address, value), nested calls as one line. The first line marked '!=' is the
        first value the two builds disagree on -- trace that value backwards (last_writer)."""
        import difflib
        k = int(stock_index); s, c, pairs = self._pairs(context, k)
        y = next((yy for xx, yy in pairs if xx == k), None)
        if k >= len(s): return 'no stock call #%d in %s' % (k, context)
        if y is None:
            # a call the candidate SKIPPED (or added) was decided in its parent: compare the parent instead --
            # its loads show the value the branch decision read
            d0 = s[k][1]; par = next((j for j in range(k - 1, max(-1, k - 20000), -1) if s[j][1] < d0), None)
            if par is None: return 'stock call #%d has no candidate counterpart and no parent in %s' % (k, context)
            pc_ = self.t_compare_call(context, par, include_stack)
            # the DECISION WINDOW: the parent's own loads between its last call both builds made and the point
            # where they part -- exactly the values the branch read (run 11 spent 3 turns hand-computing that
            # address: the C's int* + 0xb read byte 0x2c, which this window shows as a different load)
            L = pc_.splitlines(); body = [i for i, l in enumerate(L) if l[:2] in ('!=', '  ', '~ ')]
            first = next((i for i in body if L[i].startswith('!=') and 'CALL' in L[i]), None)
            win = ''
            if first is not None:
                prev = max([i for i in body if i < first and L[i].startswith('  ') and 'CALL' in L[i]] or [body[0] - 1])
                rows = L[prev + 1:first + 1]
                win = ('DECISION WINDOW -- what the parent read between its last common call and the point where the '
                       'builds part (stock | candidate). A load at a DIFFERENT ADDRESS in the candidate means its C '
                       'computes the address differently (pointer scaling B-9, wrong offset or width); the same address '
                       'with a different VALUE means the data differs (last_writer it); identical loads mean the C '
                       'condition itself differs:\n' + '\n'.join(rows or ['  (no loads between them: the decision '
                       'used a register -- a returned value or argument)']) + '\n\n')
            return ('stock call #%d (%s) has no candidate counterpart: the candidate skipped it, so the decision was '
                    'made in its parent, stock call #%d.\n\n%sFull comparison of the parent:\n%s'
                    % (k, self._M.name.get(s[k][0], '?') if hasattr(self, '_M') else '?', par, win, pc_) +
                    '\n\nIf no load, store or returned value above differs (other than the skipped call), the inputs '
                    'are the same and the candidate\'s C DECIDES differently: compare the parent\'s C (read_source) '
                    'with its stock branch around the call (stock_disasm of the parent) -- a wrong condition, a '
                    'missing call, or a call the decompiler folded into a different branch.')
        A = self._own('stock', context, s[k], 2000); B = self._own('candidate', context, c[y], 2000)
        if not include_stack:    # frame layouts and spills differ by compiler: stack traffic never lines up
            A = [e for e in A if e[1] != 'stk']; B = [e for e in B if e[1] != 'stk']
        key = lambda e: (e[0], e[1] if e[1] == 'stk' or e[0] != 'CALL' else None, e[2] if e[0] == 'CALL' else None)
        def retv(v):        # a returned code pointer / stack address compares by kind, not raw value
            if v is None: return None
            if 0x10000000 <= v < 0x10c00000: return 'code'
            return v
        masks = self._stock_arity_masks() or {}
        pg_s0, pg_c0 = s[k][2][9], c[y][2][9]
        def _call_arg_key(v, cand, pages):
            if any(p_ and p_ - 0x4000 <= v < p_ + 0x8000 for p_ in pages): return 'stk'
            if 0x10000000 <= v < 0x10c00000:
                f_, _ = self._M.fn(v, cand)
                return ('fn', f_) if f_ is not None else v
            return v
        def _call_live_args(e, cand, pages):
            if len(e) < 5 or not e[4]:
                return []
            mask = masks.get(e[1], 1) if e[1] is not None else 1
            hi = max((j + 1 for j in range(4) if mask & (1 << j)), default=0)
            out_a = []
            for j in range(hi):
                v = e[4][j]
                ak = _call_arg_key(v, cand, pages)
                if ak == 'stk': s_v = 'stk'
                elif isinstance(ak, tuple) and ak[0] == 'fn': s_v = '&' + self._M.name.get(ak[1], hex(ak[1]))
                else: s_v = '0x%x' % v
                out_a.append((j, mask & (1 << j), ak, s_v))
            return out_a
        def _call_args_diff(a, b):
            la = _call_live_args(a, False, a[5] if len(a) > 5 else pg_s0)
            lb = _call_live_args(b, True, b[5] if len(b) > 5 else pg_c0)
            return any(xa[1] and xa[2] != xb[2] for xa, xb in zip(la, lb))
        sm = difflib.SequenceMatcher(None, [key(e) for e in A], [key(e) for e in B], autojunk=False)
        s_args = s[k][2][5:9]; c_args = c[y][2][5:9]
        def _param_off(addr, args):
            if not isinstance(addr, int):
                return ''
            best = None
            for idx_, base in enumerate(args):
                if base >= 0x40000000 and 0 <= addr - base < 0x400:
                    cand_ = (addr - base, idx_)
                    if best is None or cand_ < best:
                        best = cand_
            return ' @(param_%d+0x%x)' % (best[1] + 1, best[0]) if best is not None else ''
        def fmt_raw(e, cand=False):
            if e[0] == 'CALL':
                pgs = e[5] if len(e) > 5 else (pg_c0 if cand else pg_s0)
                la = _call_live_args(e, cand, pgs)
                alist = ('(%s)' % ', '.join(x[3] for x in la)) if la else ''
                return 'CALL %s%s%s' % (e[2], alist, ' -> r4=0x%x' % e[3] if e[3] is not None else ' -> (never returned / crashed)')
            if e[0] == 'RET':
                return 'RET r4=0x%x' % e[2]
            return '%s %s=%s' % (e[0], 'stk' if e[1] == 'stk' else '0x%08x' % e[1], e[2] if isinstance(e[2], str) else '0x%x' % e[2])
        fmt = lambda e, args, cand=False: fmt_raw(e, cand) + (_param_off(e[1], args) if e[0][:2] in ('LD', 'ST') else '')
        d0 = s[k][1]; par = next((j for j in range(k - 1, max(-1, k - 20000), -1) if s[j][1] < d0), None)
        fn_name = self._M.name.get(s[k][0], '?') if s[k][0] else '?'
        par_name = self._M.name.get(s[par][0], '?') if par is not None else None
        fmt_args = lambda a: 'r4=0x%x r5=0x%x r6=0x%x r7=0x%x' % tuple(a)
        args_line = ('entry args (both): %s' % fmt_args(s_args) if tuple(s_args) == tuple(c_args)
                     else 'entry args: stock (%s) | cand (%s)' % (fmt_args(s_args), fmt_args(c_args)))
        out = ['stock call #%d (cand #%d): %s %s -- own loads/stores, stock | candidate\n%s%s' % (
            k, y, fn_name, source_banner(fn_name), args_line,
            '\n(called by stock call #%d %s %s: compare_call that index to see how the caller computed the arguments)'
            % (par, par_name, source_tag(par_name)) if par is not None else '')]
        rows = []
        for op, i1, i2, j1, j2 in sm.get_opcodes():
            for t in range(max(i2 - i1, j2 - j1)):
                a = A[i1 + t] if i1 + t < i2 else None; b = B[j1 + t] if j1 + t < j2 else None
                diff = op != 'equal' or (a[0] in ('LD8', 'LD16', 'LD32', 'ST8', 'ST16', 'ST32', 'RET')
                                         and a[2] != b[2] and not (a[1] == 'stk' and b[1] == 'stk' and a[0].startswith('ST'))) \
                       or (a[0] == 'CALL' and (_call_args_diff(a, b) or (retv(a[3]) != retv(b[3]) and not (
                           any(p_ and p_ - 0x4000 <= (a[3] or 0) < p_ + 0x8000 for p_ in s[k][2][9])))))
                rows.append([('!=' if diff else '  '), a, b])
        # pointers that differ only in ADDRESS: same object behind them (allocation order) -> '≈', not '!='
        import memreplay as MR
        cand_rows = [r for r in rows if r[0] == '!=' and r[1] and r[2] and r[1][0][:2] in ('LD', 'ST')
                     and r[1][0] == r[2][0] and isinstance(r[1][2], int) and isinstance(r[2][2], int)
                     and MR.is_ram(r[1][2]) and MR.is_ram(r[2][2]) and len(r[1]) > 4 and len(r[2]) > 4][:40]
        if cand_rows:
            pg_s, pg_c = s[k][2][9], c[y][2][9]
            def key_(v, cand, pages):
                if any(p_ and p_ - 0x4000 <= v < p_ + 0x8000 for p_ in pages): return 'stk'
                if 0x10000000 <= v < 0x10c00000:
                    f_, _ = self._M.fn(v, cand); return ('fn', f_) if f_ is not None else v
                return v
            ss = MR.snapshots(self.case['stock'], [(r[1][4], r[1][2]) for r in cand_rows])
            sc = MR.snapshots(self.case['cand'], [(r[2][4], r[2][2]) for r in cand_rows])
            for r in cand_rows:
                if key_(r[1][2], False, pg_s) == 'stk' and key_(r[2][2], True, pg_c) == 'stk':
                    r[0] = '≈ '; continue
                if MR.same_object(ss[(r[1][4], r[1][2])], sc[(r[2][4], r[2][2])],
                                  lambda v: key_(v, False, pg_s), lambda v: key_(v, True, pg_c)):
                    r[0] = '≈ '
        # the same access on both sides, only in a different order (scheduling): '~', not a difference
        for n, r in enumerate(rows):
            if r[0] != '!=' or (r[1] is None) == (r[2] is None): continue
            mine = r[1] or r[2]
            for m in range(max(0, n - 4), min(len(rows), n + 5)):
                o = rows[m]
                if o is r or o[0] != '!=' or (o[1] is None) == (o[2] is None): continue
                other = o[1] or o[2]
                if (r[1] is None) != (o[1] is None) and fmt_raw(other) == fmt_raw(mine):
                    r[0] = o[0] = '~ '; break
        def _call_arg_diffs_str(a, b):
            la = _call_live_args(a, False, a[5] if len(a) > 5 else pg_s0)
            lb = _call_live_args(b, True, b[5] if len(b) > 5 else pg_c0)
            return '; '.join('r%d: %s vs %s' % (4 + xa[0], xa[3], xb[3])
                             for xa, xb in zip(la, lb) if xa[1] and xa[2] != xb[2])
        diff_idxs = [i for i, r in enumerate(rows) if r[0] == '!=']
        low_hits = []
        seen_low = set()
        nested_arg_diffs = []
        for i, r in enumerate(rows):
            for side_lbl, e_ in (('stock', r[1]), ('candidate', r[2])):
                if e_ and e_[0][:2] in ('LD', 'ST') and isinstance(e_[1], int) and 0 <= e_[1] < 0x1000:
                    op_w = 'reads' if e_[0].startswith('LD') else 'writes'
                    k_low = (side_lbl, op_w)
                    if k_low not in seen_low:
                        seen_low.add(k_low)
                        low_hits.append((side_lbl, op_w, e_[1]))
            if r[0] == '!=' and r[1] and r[2] and r[1][0] == 'CALL' and r[2][0] == 'CALL' and _call_args_diff(r[1], r[2]):
                nested_arg_diffs.append('%s (%s)' % (r[1][2], _call_arg_diffs_str(r[1], r[2])))
        # Elide long runs of matching rows so later differences are not pushed past the 8000-char cap
        n_rows = len(rows)
        if n_rows > 40 and diff_idxs:
            keep = set(range(min(4, n_rows))) | set(range(max(0, n_rows - 2), n_rows))
            for di in diff_idxs:
                for off_ in range(-2, 3):
                    if 0 <= di + off_ < n_rows:
                        keep.add(di + off_)
        else:
            keep = set(range(n_rows))
        body = []
        first = None
        i = 0
        while i < n_rows:
            if i not in keep:
                j_ = i
                while j_ < n_rows and j_ not in keep:
                    j_ += 1
                if j_ - i >= 5:
                    body.append('   ... (%d matching rows elided) ...' % (j_ - i))
                    i = j_
                    continue
            r = rows[i]
            if r[0] == '!=' and first is None:
                first = len(body) + 1
            body.append('%s %-56s | %s' % (r[0], fmt(r[1], s_args, False) if r[1] else '-', fmt(r[2], c_args, True) if r[2] else '-'))
            i += 1
        meta = []
        if diff_idxs:
            meta.append('(first difference at line %d; "~" = same access, different order; "≈" = a pointer to the '
                        'same object at a different address)' % (first or 1))
        else:
            meta.append('(NO memory value differs in this call: any difference in what it passes on is computed in '
                        'REGISTERS -- call_site on the call it passes them to shows both builds\' instructions)')
        for side_lbl, op_w, addr_ in low_hits:
            meta.append('!! %s %s address 0x%x (< 0x1000: a null/garbage pointer -- NOT cosmetic; trace where that pointer came from)'
                        % (side_lbl, op_w, addr_))
        raw_text = '\n'.join(out + meta + body)
        if nested_arg_diffs or len(raw_text) > 7800:
            s_parts = ['%d differing rows' % len(diff_idxs)]
            if nested_arg_diffs:
                shown = nested_arg_diffs[:6]
                more = (' (+%d more)' % (len(nested_arg_diffs) - 6)) if len(nested_arg_diffs) > 6 else ''
                s_parts.append('nested calls with differing args: ' + '; '.join(shown) + more)
            meta.insert(1, 'SUMMARY: ' + '; '.join(s_parts))
        full = '\n'.join(out + meta + body)
        if len(full) > 8000:
            full = full[:7920] + '\n... (truncated at 8000 chars -- see SUMMARY / !! alerts above)'
        return full

    def t_last_writer(self, side, address, context, call_index):
        """who last STORED to an address before call #call_index of a context (any context may have
        written it): the stores, newest last, with the value and the function that executed each"""
        import etr
        self._M = maps_for(self.case.get('cand_map'))
        a0 = int(str(address), 16) if isinstance(address, str) else int(address)
        seq = self._seq(side).get(context) or []
        if not 0 <= int(call_index) < len(seq): return 'no call #%s in %s' % (call_index, context)
        pos0 = seq[int(call_index)][3]
        found, partial = self._last_stores(side, a0, pos0, 4)
        cand = side != 'stock'
        hits = [self._store_line(side, *f) for f in found[-8:]]
        if partial is not None:
            hits.insert(0, '(searched only the %d trace records before the call: stores older than that are not listed)'
                        % (pos0 - partial))
        return ('last stores overlapping 0x%08x..0x%08x (4-byte query only; neighboring bytes not shown) before %s call #%s, %s side, newest last:\n' % (a0, a0 + 3, context, call_index, side)
                + '\n'.join(hits)) if hits else 'nothing stored to 0x%08x..0x%08x anywhere in the trace before that call (searched back to record 0)' % (a0, a0 + 3)

    _HW_START_REGS = {
        0x40060080: ('IMGP-A', 0x40060000),
        0x40060100: ('IMGP-B', 0x40060000),
        0x400600c0: ('IMGP-C', 0x40060000),
        0x40021000: ('RESCON0', 0x40020000),
        0x400f1000: ('RESCON1', 0x400f0000),
    }
    _HW_OUT_REGS = {
        0x40060098: (0x40060000, 0),
        0x40021008: (0x40020000, 0), 0x40021010: (0x40020000, 1),
        0x40021018: (0x40020000, 2), 0x40021020: (0x40020000, 3),
        0x400f1008: (0x400f0000, 0), 0x400f1010: (0x400f0000, 1),
        0x400f1018: (0x400f0000, 2), 0x400f1020: (0x400f0000, 3),
    }

    def _call_with_parent(self, side, ctx, pos):
        """(call_idx, fn_name, parent_idx, parent_name) for the call open in `ctx` at trace record `pos`"""
        cj = self._open_idx(side, ctx, pos)
        if cj is None:
            return None, None, None, None
        seq_t = self._seq(side).get(ctx) or []
        fn = self._M.name.get(seq_t[cj][0], '?') if seq_t[cj][0] is not None else '?'
        d0 = seq_t[cj][1]
        par = next((p for p in range(cj - 1, max(-1, cj - 200), -1) if seq_t[p][1] < d0), None)
        pfn = (self._M.name.get(seq_t[par][0], '?') if seq_t[par][0] is not None else '?') if par is not None else None
        return cj, fn, par, pfn

    def _hwst_arming(self, side, hw_pos, hw_addr):
        """identify which hardware engine (IMGP / RESCON0 / RESCON1) produced the HWST at `hw_pos`
        writing `hw_addr`, and which CPU call armed it (+ programmed its output address)."""
        import bisect, etr
        if hw_pos is None:
            return None
        ck = self._ck(side)
        marks = Session.MARKS.get(ck)
        if not marks:
            return None
        cache = getattr(self, '_hwst_cache', None)
        if cache is None:
            cache = self._hwst_cache = {}
        # Consecutive bytes of one DMA burst share the same arming call: reuse within 64 records / 4KB
        for (c_ck, c_pos, c_pg), val in cache.items():
            if c_ck == ck and c_pg == (hw_addr >> 12) and abs(c_pos - hw_pos) <= 64:
                return val
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        best = None
        for span in (250000, 750000, 2000000):
            mi = max(0, bisect.bisect_right(marks, max(0, hw_pos - span), key=lambda x: x[0]) - 1)
            start_pos, tok = marks[mi] if marks[mi][0] < hw_pos else (0, None)
            last_trig = {}
            out_addrs = {}   # base -> {ch: (ram_addr, write_pos, write_ctx)}
            half_hi = {}     # reg_addr -> (hi16, write_pos, write_ctx)
            for pos, _t, rec in etr.decode_from(tr, tok):
                if pos >= hw_pos:
                    break
                tp = rec[2]
                if tp not in (0x12, 0x14):
                    continue
                a, v = rec[3], rec[4]
                if tp == 0x14 and a in Session._HW_OUT_REGS:
                    base, ch = Session._HW_OUT_REGS[a]
                    if v & 0x3fffffff:
                        out_addrs.setdefault(base, {})[ch] = (0x80000000 | (v & 0x3fffffff), pos, rec[1])
                    else:
                        out_addrs.get(base, {}).pop(ch, None)
                elif tp == 0x12:
                    if a in Session._HW_OUT_REGS:
                        half_hi[a] = (v & 0xffff, pos, rec[1])
                    elif (a - 2) in Session._HW_OUT_REGS and (a - 2) in half_hi:
                        hi16, _, _ = half_hi[a - 2]
                        full = (hi16 << 16) | (v & 0xffff)
                        base, ch = Session._HW_OUT_REGS[a - 2]
                        if full & 0x3fffffff:
                            out_addrs.setdefault(base, {})[ch] = (0x80000000 | (full & 0x3fffffff), pos, rec[1])
                        else:
                            out_addrs.get(base, {}).pop(ch, None)
                if a in Session._HW_START_REGS and (v & 0x4000):
                    ename, base = Session._HW_START_REGS[a]
                    last_trig[ename] = (pos, rec[0], rec[1], base, dict(out_addrs.get(base, {})))
            for ename, info in last_trig.items():
                tpos, tic, tctx, base, outs = info
                matched = [(hw_addr - oa, oa, opos, octx) for oa, opos, octx in outs.values()
                           if 0 <= hw_addr - oa < 0x200000]
                matched.sort()
                score = (0 if matched else 1, matched[0][0] if matched else (1 << 30), -tpos)
                if best is None or score < best[0]:
                    best = (score, ename, info, matched[0] if matched else None)
            if best is not None and (best[0][0] == 0 or start_pos == 0):
                break
        if best is None:
            cache[(ck, hw_pos, hw_addr >> 12)] = None
            return None
        _, ename, (tpos, tic, tctx, base, _outs), dst_hit = best
        cj, fn, par, pfn = self._call_with_parent(side, tctx, tpos)
        dst_info = None
        if dst_hit is not None:
            _, oa, opos, octx = dst_hit
            oj, ofn, opar, opfn = self._call_with_parent(side, octx, opos)
            dst_info = (oa, octx, oj, ofn, opar, opfn)
        res = (ename, base, tic, tctx, cj, fn, par, pfn, dst_info)
        cache[(ck, hw_pos, hw_addr >> 12)] = res
        return res

    def _store_line(self, side, r, w, fn, j, pos=None):
        cand = side != 'stock'
        hw = r[2] == 0x26
        a, v = (r[4], r[5]) if hw else (r[3], r[4])
        fn_name = self._M.name.get(self._M.fn(fn, cand)[0], hex(fn)) if fn else '?'
        if hw:
            arm = self._hwst_arming(side, pos, a)
            if arm is not None:
                ename, base, tic, tctx, cj, afn, par, pfn, dst_info = arm
                arm_part = ('armed by %s #%d %s %s' % (tctx, cj, afn, source_tag(afn))) if cj is not None else ('armed in %s' % tctx)
                if par is not None and par != cj:
                    arm_part += ' (in #%d %s %s)' % (par, pfn, source_tag(pfn))
                dst_part = ''
                if dst_info is not None:
                    oa, octx, oj, ofn, opar, opfn = dst_info
                    # Prefer the programming parent (e.g. configure_sensor_readout_params_10505030) when distinct from arming parent
                    pick_j, pick_fn = (opar, opfn) if opar is not None else (oj, ofn)
                    if pick_j is not None and not (octx == tctx and pick_j in (cj, par)):
                        dst_part = '; dst 0x%08x set in %s #%d %s %s' % (oa, octx, pick_j, pick_fn, source_tag(pick_fn))
                    elif oa is not None:
                        dst_part = '; dst 0x%08x' % oa
                return ('%10d %-8s HWST%d 0x%08x = 0x%x   HARDWARE store (%s @ 0x%08x; %s%s; may fire asynchronously -- CPU running %s)'
                        % (r[0], r[1], w * 8, a, v, ename, base, arm_part, dst_part, fn_name))
            return ('%10d %-8s HWST%d 0x%08x = 0x%x   HARDWARE store (DMA / IMGP / RESCON -- may fire asynchronously; task running at DMA time: %s%s -- check which task armed the engine just before this icount)'
                    % (r[0], r[1], w * 8, a, v, fn_name, (', %s #%d' % (r[1], j)) if j is not None else ''))
        return ('%10d %-8s ST%d 0x%08x = 0x%x   in %s %s' % (r[0], r[1], w * 8, a, v, fn_name, source_banner(fn_name))
                + ('   (%s call #%d -- calls / effects / compare_call take this index)' % (r[1], j) if j is not None else ''))

    def _last_stores(self, side, a0, pos0, nbytes=4, want=8):
        """the stores (CPU and hardware) overlapping [a0, a0+nbytes) before record #pos0, oldest first, each as
        (record, width, function running, its call index, trace record pos); and where the search stopped early (else None)"""
        import etr
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        found = []; partial = None
        # backwards in windows that double from a resume mark: recent writers cost a short decode, an
        # address written only at boot costs one pass. Inside a window the context's call stack is
        # tracked; a store under a call opened before the window gets it from the call sequence.
        import bisect
        marks = Session.MARKS[self._ck(side)]
        end, span = pos0, Session.MARK
        while True:
            mi = max(0, bisect.bisect_right(marks, end - span, key=lambda x: x[0]) - 1)
            start, tok = marks[mi] if marks and marks[mi][0] < end else (0, None)
            if start >= end: start, tok = 0, None
            stk = {}; win = []
            for pos, _t, r in etr.decode_from(tr, tok):
                if pos >= end: break
                if r[2] == 0x20:
                    stk.setdefault(r[1], []).append(r[3])
                elif r[2] == 0x21:
                    if stk.get(r[1]): stk[r[1]].pop()
                elif (r[2] & 0x10 and r[2] < 0x20) or r[2] == 0x26:
                    w, a_ = (r[3], r[4]) if r[2] == 0x26 else (r[2] & 0xf, r[3])
                    if a_ < a0 + nbytes and a_ + w > a0:
                        fn = stk[r[1]][-1] if stk.get(r[1]) else self._open_call(side, r[1], pos)
                        win.append((r, w, fn, self._open_idx(side, r[1], pos), pos))
            found = win + found
            if len(found) >= want or start == 0: break
            if found and pos0 - start >= 16 * Session.MARK:      # the newest writers are what matters
                partial = start; break
            end, span = start, span * 2
        return found, partial

    def t_who_drew(self, screen, x, y):
        """who drew pixel (x, y) of a screen: the last stores (CPU or hardware) to that pixel's framebuffer
        bytes -- layer B (overlay) brightness, its alpha nibble, layer A (background) brightness -- before the
        screen was shown, in each build, with the function and call index that wrote them"""
        import frames as FR
        self._M = maps_for(self.case.get('cand_map'))
        n, x, y = int(screen), int(x), int(y)
        if not (0 <= x < FR.W and 0 <= y < FR.H): return 'x must be 0..639 and y 0..479'
        out = ['pixel (%d, %d) of screen %d -- the last writes to its framebuffer bytes before the screen was shown, '
               'newest last:' % (x, y, n)]
        for side in ('stock', 'candidate'):
            tr = self.case['stock'] if side == 'stock' else self.case['cand']
            meta = {f[0]: f for f in FR.load(tr + '.frames')}
            if n not in meta: out.append('--- %s: no screen %d captured in this trace' % (side, n)); continue
            self._seq(side)
            pos0 = Session.FRAMEPOS.get(self._ck(side), {}).get(n)
            if pos0 is None: out.append('--- %s: screen %d has no FRAME record in the trace' % (side, n)); continue
            pa = FR.rgb(tr + '.frames', n)
            o = (y * FR.W + x) * 3
            out.append('--- %s (pixel RGB %s) ---' % (side, tuple(pa[o:o + 3]) if pa else '?'))
            for what, addr in FR.addresses(meta[n][3], x, y).items():
                found, partial = self._last_stores(side, addr, pos0, 1, 3)
                out.append('  %s 0x%08x:%s' % (what, addr, '' if found else ' never written in the trace'))
                out += ['    ' + self._store_line(side, *f) for f in found[-3:]]
        return '\n'.join(out)[:7000]

    def _icall_targets(self, side):
        """return address -> Counter(callee name) over every call the trace saw: names what an indirect
        `call @rX` actually reached (a vtable / function-pointer call has no target in the listing)"""
        import collections, etr
        self._M = maps_for(self.case.get('cand_map'))
        tr_ = self.case['stock'] if side == 'stock' else self.case['cand']
        key = '_ict_%s_%s' % (side, os.path.getmtime(tr_))
        if not hasattr(self, key):
            d = collections.defaultdict(collections.Counter)
            for ctx, seq in self._seq(side).items():
                for f, _, r, *_ in seq:
                    d[r[4]][self._M.name.get(f, hex(r[3])) if f is not None else hex(r[3])] += 1
            setattr(self, key, d)
        return getattr(self, key)

    @staticmethod
    def _gloss(lines):
        """append a C-style reading of every FR instruction, destination FIRST. FR writes the destination LAST
        (`mov r11,r5` sets r5; `addn r14,r11` sets r11) and `cmp rA,rB` compares rB with rA -- the model kept
        tripping on both. Conditional branches are read through the last cmp."""
        sr = lambda r: {'sr1': 'rp', 'sr0': 'tbr', 'sr2': 'ssp', 'sr3': 'usp'}.get(r, r)
        COND = {'beq': '==', 'bne': '!=', 'blt': '<', 'bge': '>=', 'ble': '<=', 'bgt': '>', 'bc': '<u', 'bnc': '>=u',
                'bls': '<=u', 'bhi': '>u', 'bn': '<0', 'bp': '>=0', 'bv': 'overflow', 'bnv': 'no overflow'}
        SZ = {'ld': 'u32', 'lduh': 'u16', 'ldub': 'u8', 'st': 'u32', 'sth': 'u16', 'stb': 'u8'}
        def mem(a):
            a = a.strip()
            m = re.fullmatch(r'@\(r13,(r\d+)\)', a)
            if m: return '(r13 + %s)' % m.group(1)
            m = re.fullmatch(r'@\((r1[45]),(-?(?:0x[0-9a-f]+|\d+))\)', a)
            if m: return '(%s %s 0x%x)' % (m.group(1), '-' if int(m.group(2), 0) < 0 else '+', abs(int(m.group(2), 0)))
            m = re.fullmatch(r'@(r\d+)', a)
            if m: return m.group(1)
            return None
        last_cmp = None; out = []; prev_delay = None
        for l in lines:
            m = re.match(r'(.*?[0-9a-f]{8}:\s*)(\S+)\s*([^;]*?)\s*(;.*)?$', l)
            if not m: out.append(l); prev_delay = None; continue
            op, args = m.group(2), m.group(3).strip()
            ops = [x.strip() for x in re.split(r',(?![^(]*\))', args)] if args else []
            base = op.split(':')[0]; dly = op.endswith(':d') or op.startswith('call:d')
            g = None
            try:
                if base in ('ld', 'lduh', 'ldub') and len(ops) == 2:
                    if ops[0] == '@r15+': g = '%s = pop' % sr(ops[1])
                    else:
                        a = mem(ops[0]); g = a and '%s = *(%s *)%s' % (ops[1], SZ[base], a)
                elif base in ('st', 'sth', 'stb') and len(ops) == 2:
                    if ops[1] == '@-r15': g = 'push %s' % sr(ops[0])
                    else:
                        a = mem(ops[1]); g = a and '*(%s *)%s = %s' % (SZ[base], a, sr(ops[0]))
                elif base == 'mov' and len(ops) == 2: g = '%s = %s' % (sr(ops[1]), sr(ops[0]))
                elif base == 'ldi' and len(ops) == 2:
                    k = ops[0].lstrip('#').split()[0]
                    g = '%s = %s%s' % (ops[1], k, ' (8-bit, zero-extended)' if op == 'ldi:8' else '')
                elif base in ('add', 'addn', 'add2', 'addn2') and len(ops) == 2: g = '%s += %s' % (ops[1], ops[0].lstrip('#'))
                elif base in ('sub', 'subn') and len(ops) == 2: g = '%s -= %s' % (ops[1], ops[0])
                elif base in ('and', 'or', 'eor') and len(ops) == 2:
                    g = '%s %s= %s' % (ops[1], {'and': '&', 'or': '|', 'eor': '^'}[base], ops[0])
                elif base in ('lsl', 'lsr', 'asr') and len(ops) == 2:
                    g = '%s %s= %s' % (ops[1], {'lsl': '<<', 'lsr': '>>', 'asr': '>>'}[base], ops[0].lstrip('#')) + (' (arith)' if base == 'asr' else '')
                elif base in ('extsb', 'extsh', 'extub', 'extuh') and ops:
                    g = '%s = (%s)%s' % (ops[0], {'extsb': 's8', 'extsh': 's16', 'extub': 'u8', 'extuh': 'u16'}[base], ops[0])
                elif base == 'cmp' and len(ops) == 2:
                    last_cmp = (ops[1], ops[0].lstrip('#')); g = 'compare %s with %s' % last_cmp
                elif base in COND:
                    tgt = (ops[0] if ops else op.split(':', 1)[-1]).replace('d ', '').strip()
                    c = COND[base]
                    cond = ('%s %s %s' % (last_cmp[0], c, last_cmp[1]) if last_cmp and c not in ('<0', '>=0', 'overflow', 'no overflow')
                            else '(flags %s)' % c)
                    g = 'if (%s) goto %s%s' % (cond, tgt, ' -- after the next instruction (delay slot) runs' if dly else '')
                elif base == 'bra': g = 'goto %s%s' % (ops[0] if ops else '', ' after the delay slot' if dly else '')
                elif base == 'jmp': g = 'goto %s%s' % (ops[0].lstrip('@') if ops else '', ' after the delay slot' if dly else '')
                elif base == 'call':
                    g = 'call %s%s' % (ops[0].lstrip('@') if ops else '', ' -- the NEXT instruction (delay slot) runs first' if dly else '')
                elif base == 'ret': g = 'return%s' % (' after the delay slot' if dly else '')
                elif base == 'reti': g = 'return from interrupt / resume task'
                elif base == 'int': g = 'syscall trap %s (service in r12)' % (ops[0] if ops else '')
                elif base == 'enter' and ops: g = 'frame: push r14; r14 = sp; sp -= %s' % ops[0].lstrip('#')
                elif base == 'leave': g = 'frame: sp = r14; pop r14'
                elif base in ('stm0', 'stm1'): g = 'push registers %s' % args
                elif base in ('ldm0', 'ldm1'): g = 'pop registers %s' % args
                elif base == 'addsp' and ops: g = 'sp += %s' % ops[0].lstrip('#')
                elif base in ('mul', 'mulu', 'mulh', 'muluh') and len(ops) == 2: g = 'mdl = %s * %s' % (ops[1], ops[0])
            except Exception:
                g = None
            if op.startswith(('b', 'call', 'jmp', 'ret')) and not op.startswith('bandl'):
                last_cmp = None if not base in COND else last_cmp
            if prev_delay and g:
                g = '[delay slot of the %s above: runs BEFORE it] %s' % (prev_delay, g)
            out.append(l + ('      => ' + g if g else ''))
            prev_delay = (base if base in ('call', 'jmp', 'ret', 'bra') else 'branch') if dly else None
        return out

    @staticmethod
    def _consts(lines):
        """annotate what straight-line constant setup computes, so nobody does it in their head:
        `ldi:8 #0xd8,r11; extsb r11` -> r11 = -0x28 ; `ldi:8 #0x4,r13; ld @(r13,r0),r12` -> @(r0+0x4)"""
        known = {}; out = []
        for l in lines:
            m = re.match(r'(.*?[0-9a-f]{8}:\s*)(\S+)\s*(.*)$', l)
            if not m: out.append(l); known.clear(); continue
            op, args = m.group(2), m.group(3); note = ''
            regs = re.findall(r'\br(\d+)\b', args)
            for a, b in re.findall(r'@\(r(\d+),r(\d+)\)', args):
                for x, y in ((a, b), (b, a)):
                    if x in known and x not in ('14', '15'):
                        v = known[x]; note = '@(r%s%s0x%x)' % (y, '-' if v < 0 else '+', abs(v)); break
            mi = re.match(r'#(-?0x[0-9a-f]+|-?\d+)', args)
            if op.startswith('ldi') and mi and regs:
                known[regs[-1]] = int(mi.group(1), 0)
            elif op in ('extsb', 'extsh') and regs and regs[0] in known:
                b = 8 if op == 'extsb' else 16; v = known[regs[0]] & ((1 << b) - 1)
                known[regs[0]] = v - (1 << b) if v & (1 << (b - 1)) else v
                note = 'r%s = %s0x%x' % (regs[0], '-' if known[regs[0]] < 0 else '', abs(known[regs[0]]))
            elif op.startswith(('b', 'call', 'jmp', 'ret')) and not op.startswith('bandl'):
                known.clear()
            elif regs and not op.startswith(('st', 'cmp', 'btst')):
                known.pop(regs[-1], None)            # the destination register changed
            out.append(l + ('      ; ' + note if note else ''))
        return out

    def _disasm(self, side, start, end, mark=None):
        """frdis listing of [start, end) on one image, indirect calls annotated with their traced targets"""
        import etr
        self._M = maps_for(self.case.get('cand_map'))
        env = dict(ENV, K10D_BIN=CAND_BIN) if side != 'stock' else ENV
        out = subprocess.run(['python3', os.path.join(HERE, 'frdis.py'), '%x' % start, '%x' % end],
                             capture_output=True, text=True, env=env, cwd=ROOT).stdout
        tg = self._icall_targets(side); lines = []
        for l in out.splitlines():
            m = re.match(r'\s*([0-9a-f]{8}):\s*(.*)', l)
            if not m: lines.append(l); continue
            a = int(m.group(1), 16); ins = m.group(2)
            if re.match(r'call(:d)?\s+@r\d+', ins):
                hit = tg.get(a + (4 if ins.startswith('call:d') else 2))
                if hit: l += '      ; -> ' + ', '.join('%s (%dx)' % kv for kv in hit.most_common(3)) + ' (traced)'
            lines.append(('>> ' if mark is not None and a == mark else '   ') + hexify(l.strip()))
        return self._gloss(self._consts(lines))

    def _traced_values(self, side, context, e, lines, idx):
        """the loads/stores just before a call, paired backwards with the trace's memory records:
        shows the VALUE each instruction read or wrote. Straight-line code only (stops at a branch,
        call or ldm/stm), plus the call's delay slot."""
        import etr, collections
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        pos0 = e[3]; recent = collections.deque(maxlen=40)
        import bisect
        seq = self._seq(side).get(context) or []
        i0 = bisect.bisect_left(seq, pos0, key=lambda x: x[3])
        for pos, r in self._from(side, seq[i0 - 1] if 0 < i0 <= len(seq) and seq[i0 - 1][3] < pos0 else None):
            if r[1] != context: continue
            if r[2] == 0x20:
                if pos == pos0: break
                recent.clear()                          # a nested call: its effects are not ours
            elif r[2] < 0x20: recent.append(r)
        recs = list(recent)
        def mem(l):
            m = re.search(r'[0-9a-f]{8}:\s*(\S+)\s*(.*)', l)
            return m and '@' in m.group(2) and m.group(1)[:3] not in ('ldm', 'stm') and not m.group(1).startswith('call')
        order = [idx + 1] if idx + 1 < len(lines) and mem(lines[idx + 1]) else []      # delay slot runs last
        for i in range(idx - 1, -1, -1):
            if re.search(r'[0-9a-f]{8}:\s*(b\w*:|b\w* |call|jmp|ret|ldm|stm)', lines[i]): break
            if mem(lines[i]): order.append(i)
        for i, r in zip(order, reversed(recs)):
            kind = 'ST' if r[2] & 0x10 else 'LD'
            lines[i] += '      ; %s 0x%08x = 0x%x (traced)' % ('wrote' if kind == 'ST' else 'read', r[3], r[4])

    def t_rom_words(self, side, address, count=16):
        """32-bit words of the stock or candidate IMAGE (ROM data: vtables, tables, constants), code
        pointers named. Not for RAM (0x8xxxxxxx): use the trace (compare_call / last_writer)."""
        import etr, struct
        self._M = maps_for(self.case.get('cand_map'))
        a0 = int(str(address), 16) & ~3
        if not 0x10000000 <= a0 < 0x10c00000: return 'only the firmware image (0x10000000..0x10bfffff) is readable; RAM values come from the trace'
        img = open(CAND_BIN if side != 'stock' else STOCK_BIN, 'rb').read(); out = []
        for k in range(min(int(count), 64)):
            a = a0 + 4 * k; o = a - 0x10000000
            if o + 4 > len(img): break
            v = struct.unpack('>I', img[o:o + 4])[0]; n = ''
            if 0x10000000 <= v < 0x10c00000:
                f, off = self._M.fn(v, side != 'stock')
                if f is not None: n = '  -> %s%s' % (self._M.name.get(f, hex(f)), '+0x%x' % off if off else '')
            out.append('  %08x: %08x  (hi16 %5d / lo16 %5d)%s' % (a, v, v >> 16, v & 0xffff if v & 0xffff < 0x8000 else (v & 0xffff) - 0x10000, n))
        return '\n'.join(out)

    def t_call_site(self, context, stock_index, before=24):
        """the instructions that MADE call #stock_index, in stock and in the candidate (its aligned call):
        how each build computes the arguments. The call instruction is marked >>; indirect calls show the
        function the trace saw them reach."""
        import etr
        self._M = maps_for(self.case.get('cand_map'))
        k = int(stock_index); s, c, pairs = self._pairs(context, k)
        if k >= len(s): return 'no stock call #%d in %s' % (k, context)
        y = next((yy for xx, yy in pairs if xx == k), None)
        out = []
        for side, e in (('stock', s[k]), ('candidate', c[y] if y is not None else None)):
            if e is None: out.append('--- candidate: no aligned call ---'); continue
            ret = e[2][4]
            if side == 'stock':
                f, off = self._M.fn(ret, False); fstart = f if f is not None else ret - 0x40
                fname = self._M.name.get(f, '?')
            else:
                fname, off, _ = cand_fn(ret); fstart = ret - off if fname else ret - 0x40
            lines = self._disasm(side, fstart, ret + 6)
            if side == 'stock' and f is not None: lines = self._annotate_frame(lines, fstart, fname)
            # the call instruction: the last call before ret (ret-2 for call, ret-4 for call:d)
            idx = max((i for i, l in enumerate(lines) if re.search(r'([0-9a-f]{8}):\s*call', l)
                       and int(re.search(r'([0-9a-f]{8}):', l).group(1), 16) in (ret - 2, ret - 4)), default=len(lines) - 1)
            lines[idx] = '>>' + lines[idx][2:]
            self._traced_values(side, context, e, lines, idx)
            a4, a5, a6, a7 = e[2][5:9]
            out.append('--- %s: %s %s, call #%s (returns to 0x%08x; entry r4=0x%x r5=0x%x r6=0x%x r7=0x%x) ---'
                       % (side, fname, source_banner(fname), k if side == 'stock' else y, ret, a4, a5, a6, a7))
            out += lines[max(0, idx - int(before)):idx + 3]
        return '\n'.join(out)[:9000]

    WAKE = re.compile(r'snd_mbx|send_mbx|mbx_send|set_flg|set_event|sig_sem|wup_tsk|act_tsk|sta_tsk|rel_wai|'
                      r'snd_msg|psnd|isig|iset|ready_list_insert|wake', re.I)

    def t_who_woke(self, context, stock_index):
        """a task that stops early in the candidate usually never got woken: in STOCK, the task blocked at
        some call and resumed later; this lists what the OTHER contexts did in stock while it was blocked
        (wake-ups -- mailbox sends, event flags, semaphores, task starts -- marked <<), and whether each of
        those calls happened in the candidate at all."""
        import etr, collections
        bad = self._check_ctx(context)
        if bad: return bad
        s = self._seq('stock').get(context) or []; k = int(stock_index)
        if not 0 < k < len(s): return 'need a stock call index > 0 in %s (it has %d calls)' % (context, len(s))
        a_pos, b_pos = s[k - 1][3], s[k][3]
        between = []; state = 0
        for pos, r in self._from('stock', s[k - 1]):
            if state == 0:
                if pos == a_pos: state = 1
                continue
            if pos == b_pos: break
            if r[2] == 0x20 and r[1] != context: between.append(r)
        if not between: return 'nothing ran in other contexts between stock calls #%d and #%d of %s: it did not block there' % (k - 1, k, context)
        cand_fns = collections.Counter()
        for ctx, seq in self._seq('candidate').items():
            for f, *_ in seq: cand_fns[f] += 1
        # what identifies the wait: the object/id the task blocked on (r4 of its last calls before blocking,
        # small ids included) and the values it uses right after resuming (the message a send delivers)
        def nonstk(e, v): return v and v != 0xffffffff and not any(p_ and p_ - 0x4000 <= v < p_ + 0x8000 for p_ in e[2][9])
        waited = set(e[2][5] for e in s[max(0, k - 4):k] if nonstk(e, e[2][5]))
        used = set(v for e in s[k:k + 6] for v in e[2][5:9] if nonstk(e, v) and v > 0xffff)
        likely, summary, tail = [], collections.Counter(), []
        for r in between:
            f, _ = self._M.fn(r[3], False)
            nm = self._M.name.get(f, hex(r[3]))
            if not self.WAKE.search(nm): continue
            summary[(r[1], nm)] += 1
            row = '%10d %-7s %s' % (r[0], r[1], etr.fmt(self._M, r, False)[:110])
            tail.append(row)
            why = (['passes 0x%x, which %s uses right after resuming' % (v, context) for v in r[5:9] if v in used] +
                   (['targets 0x%x, the object %s was waiting on' % (r[5], context)] if r[5] in waited else []))
            if why: likely.append('%s\n      ^ %s   [candidate ran %s %dx anywhere]' % (row, '; '.join(why), nm, cand_fns.get(f, 0)))
        out = ['STOCK: %s blocked after call #%d (%s) and resumed at #%d; %d calls ran in other contexts meanwhile.'
               % (context, k - 1, self._M.name.get(s[k - 1][0], '?'), k, len(between))]
        out.append('LIKELY WAKER(S) -- follow that context in the candidate:' if likely else
                   'No wake-up passes the waited-on object or a value the task uses next; see the summary.')
        seen_l = set()
        for l in reversed(likely):                       # the last matching wake-up first, one per (context, call)
            key = l.split()[1] + l.split('CALL')[1].split('(')[0] if 'CALL' in l else l
            if key in seen_l: continue
            seen_l.add(key); out.append(l)
            if len(seen_l) >= 6: break
        out.append('\nWake-ups meanwhile (count per context and function; candidate count = runs anywhere):')
        for (ctx, nm), n in summary.most_common(25):
            f = next((f_ for f_, nn in self._M.name.items() if nn == nm), None)
            out.append('  %-7s %-40s %6dx   [candidate %dx]' % (ctx, nm, n, cand_fns.get(f, 0)))
        out.append('\nLast wake-ups before it resumed:')
        out += tail[-12:]
        return '\n'.join(out)[:5800]

    def t_clobber_check(self, context, call_index, side='candidate'):
        """callee-saved registers (r8-r11) across one call and every call nested in it: lists each call that
        RETURNS with r8-r11 different from what it had on entry (a function that does not preserve them,
        or whose saved copy on the stack was overwritten -- a frame overrun). Deepest first: the deepest one
        is the clobberer. Needs a trace recorded with FRN_ETRACE_REGS=1 (case / try_fix traces are)."""
        import etr
        self._M = maps_for(self.case.get('cand_map'))
        bad = self._check_ctx(context)
        if bad: return bad
        seq = self._seq(side).get(context) or []
        if not 0 <= int(call_index) < len(seq): return 'no call #%s in %s' % (call_index, context)
        pos0 = seq[int(call_index)][3]
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        stack = []; state = 0; changed = []; pending = None; nregs = 0; cand = side != 'stock'
        for pos, r in self._from(side, seq[int(call_index)]):
            if r[1] != context: continue
            if state == 0:
                if pos == pos0:
                    state = 1; pending = ('call', r)
                continue
            if r[2] == 0x25:
                nregs += 1
                if pending and pending[0] == 'call':
                    stack.append([pending[1], r[3:7]])
                elif pending and pending[0] == 'ret' and pending[2]:
                    fr = pending[2]
                    if tuple(r[3:7]) != tuple(fr[1]):
                        diffs = ['r%d 0x%x -> 0x%x' % (8 + k, a, b) for k, (a, b) in enumerate(zip(fr[1], r[3:7])) if a != b]
                        f, _ = self._M.fn(fr[0][3], cand)
                        changed.append((len(stack), self._M.name.get(f, hex(fr[0][3])), ', '.join(diffs), fr[0][0]))
                    if not stack: break
                pending = None
            elif r[2] == 0x20:
                pending = ('call', r)
            elif r[2] == 0x21:
                pending = ('ret', r, stack.pop() if stack else None)
        if not nregs:
            return 'this trace has no register records (recorded without FRN_ETRACE_REGS=1); try_fix records them'
        if not changed:
            return 'every call under %s #%s returned with r8-r11 unchanged: no callee-saved clobber here' % (context, call_index)
        changed.sort(key=lambda c: -c[0])
        return ('calls under %s #%s that RETURN with callee-saved registers changed (deepest first -- the deepest '
                'is the clobberer; its callers just pass the damage up):\n%s'
                % (context, call_index, '\n'.join('  depth %d  %-44s %s   (icount ~%d)' % c for c in changed[:20])))

    def t_arity_check(self, function):
        """which argument registers (r4..r7) STOCK's function actually reads, measured in the stock run of this
        case, against the number of parameters the C prototype declares: a C prototype with fewer parameters
        drops arguments stock passes (callers never set them); with more, it reads garbage"""
        st = self.case['stock'][:-4] + '.arity'
        if not os.path.exists(st): return 'no stock arity data for this case yet (it is recorded with the case)'
        va = stock_va(function)
        if va is None: return 'unknown function %s' % function
        row = None
        for line in open(st):
            f = line.split()
            if len(f) >= 4 and int(f[0], 16) == va: row = f; break
        rc, proto = sh(['grep', '-hE', r'\b%s\s*\(' % re.escape(function), 'cpu/include/funcs.h'])
        proto = proto.strip().splitlines()[0] if proto.strip() else '(no prototype)'
        m = re.search(r'\((.*)\)', proto); params = m.group(1).strip() if m else ''
        n = 0 if params in ('', 'void') else len(params.split(','))
        if not row: return '%s was not executed in the stock run of this case; prototype: %s' % (function, proto)
        used = int(row[2], 16); a = int(row[1])
        regs = [('r%d' % (4 + k)) for k in range(4) if used & (1 << k)]
        verdict = ('MATCH' if a == min(n, 4) else
                   'C DECLARES FEWER (%d) than stock reads (%d): callers drop arguments stock passes' % (n, a) if n < a else
                   'C declares more (%d) than stock reads (%d): extra parameters are unused or read garbage' % (n, a))
        return ('%s: stock reads %s (arity %d, %s calls); C prototype has %d parameter(s): %s\n  -> %s'
                % (function, ', '.join(regs) or 'no argument registers', a, row[3], n, proto, verdict))

    MEMS = {}
    def _mem(self, side):
        """replayed memory of a side's trace (memreplay.Mem), cached per trace file + mtime"""
        import memreplay
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        img = STOCK_BIN if side == 'stock' else (tr + '.bin' if os.path.exists(tr + '.bin') else CAND_BIN)
        return memreplay.open_mem(tr, img)

    def t_compare_args(self, context, stock_index, words=12):
        """the arguments of one aligned call, FOLLOWED THROUGH POINTERS: for every r4..r7 that points into RAM
        in both builds, the first `words` words of the object it points to (RAM replayed from the traces'
        stores, hardware stores included), compared word by word -- nested RAM pointers by what THEY point
        to (one level), code pointers by function, stack addresses as 'stack'. Two pointers to equal
        objects at different addresses (allocation order) are equal; the same pointer to different
        contents is not."""
        self._M = maps_for(self.case.get('cand_map'))
        k = int(stock_index); s, c, pairs = self._pairs(context, k)
        if k >= len(s): return 'no stock call #%d in %s' % (k, context)
        y = next((yy for xx, yy in pairs if xx == k), None)
        if y is None: return 'stock call #%d has no candidate counterpart (see align / compare_call)' % k
        es, ec = s[k], c[y]
        ms = self._mem('stock').at(es[3]); mc = self._mem('candidate').at(ec[3])
        def kind(v, pages):
            if any(p_ and p_ - 0x4000 <= v < p_ + 0x8000 for p_ in pages): return 'stack'
            if 0x80000000 <= v < 0x90000000 or 0x6a000000 <= v < 0x6a100000: return 'ram'
            if 0x10000000 <= v < 0x10c00000: return 'code'
            return 'scalar'
        def fname(v, cand):
            f, off = self._M.fn(v, cand)
            return (self._M.name.get(f, hex(f)) + ('+0x%x' % off if off else '')) if f is not None else hex(v)
        def eq(a, b, pa, pb, depth):
            if a is None and b is None: return '?'
            if a is None or b is None: return '!='
            ka, kb = kind(a, pa), kind(b, pb)
            if ka != kb: return '!='
            if ka == 'stack': return '='
            if ka == 'code': return '=' if fname(a, False) == fname(b, True) else '!='
            if ka == 'ram' and depth > 0:
                if a == b and ms.words(a, 4) == mc.words(b, 4): return '='
                sub = [eq(x, z, pa, pb, depth - 1) for x, z in zip(ms.words(a, 4), mc.words(b, 4))]
                if '!=' in sub: return '!='
                if all(x in ('=', '~') for x in sub): return '='
                return '=' if a == b else '!='
            return '=' if a == b else '!='
        def show(v, pa, cand):
            if v is None: return 'never written'
            kd = kind(v, pa)
            return 'stack' if kd == 'stack' else fname(v, cand) if kd == 'code' else '0x%x' % v
        fn_name = self._M.name.get(es[0], '?') if es[0] is not None else '?'
        d0 = s[k][1]; par = next((j_ for j_ in range(k - 1, max(-1, k - 20000), -1) if s[j_][1] < d0), None)
        par_name = self._M.name.get(s[par][0], '?') if par is not None else None
        out = ['stock call #%d (cand #%d) %s %s -- arguments followed through pointers (RAM & stack structs replayed from the '
               'traces; ? = never written in the trace)%s' % (
                   k, y, fn_name, source_banner(fn_name),
                   '\n(called by stock call #%d %s %s)' % (par, par_name, source_tag(par_name)) if par is not None else '')]
        n = max(1, min(int(words), 32))
        for j in range(4):
            vs, vc = es[2][5 + j], ec[2][5 + j]
            ks, kc = kind(vs, es[2][9]), kind(vc, ec[2][9])
            if ks in ('ram', 'stack') and kc in ('ram', 'stack'):
                ws, wc = ms.words(vs, n), mc.words(vc, n)
                rows = []; unknown = []
                for o, (a, b) in enumerate(zip(ws, wc)):
                    r_ = eq(a, b, es[2][9], ec[2][9], 1)
                    if r_ == '!=': rows.append('     +0x%02x: %-28s | %-28s' % (4 * o, show(a, es[2][9], False), show(b, ec[2][9], True)))
                    elif r_ == '?': unknown.append('+0x%02x' % (4 * o))
                where = 'stack struct, ' if (ks == 'stack' or kc == 'stack') else ''
                same = where + ('same address' if vs == vc else 'different addresses')
                out.append('  r%d: stock 0x%x | cand 0x%x (%s) -> %s%s' % (4 + j, vs, vc, same,
                           'contents DIFFER:' if rows else 'contents equal over %d words' % n,
                           ('  [unknown, never written in the trace: %s]' % ' '.join(unknown)) if unknown else ''))
                out += rows
            else:
                r_ = eq(vs, vc, es[2][9], ec[2][9], 1)
                out.append('  r%d: stock %s | cand %s  %s' % (4 + j, show(vs, es[2][9], False), show(vc, ec[2][9], True),
                           '' if r_ == '=' else r_ + (' (a value in r%d beyond the callee\'s parameters is dead)' % (4 + j) if j else '')))
        return '\n'.join(out)[:6000]

    def t_note(self, finding=''):
        """a finding that must survive: it is kept in full when old tool results are elided, and handed
        to the next attempt if this one is rejected or runs out of turns"""
        f = (finding or '').strip() if isinstance(finding, str) else str(finding).strip()
        if not f: return 'nothing noted (empty finding)'
        if f not in self.notes: self.notes.append(f)
        return 'noted (%d notes)' % len(self.notes)

    def t_read_source(self, function):
        if re.search(r'\.(asm|c|h)$', function):          # a file name: cpu/gen, cpu/src/*/, cpu/include
            for g in [os.path.join(ROOT, function)] + glob.glob(os.path.join(ROOT, 'cpu', '*', function)) + \
                     glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', function)):
                if os.path.isfile(g):
                    rel = os.path.relpath(g, ROOT)
                    if rel.startswith('cpu/src/') and rel.endswith('.c'):
                        hdr = '(C source, editable: %s)' % rel
                    elif rel.startswith('cpu/gen/') and rel.endswith('.asm'):
                        hdr = '(ASSEMBLY, %s)' % rel
                    else:
                        hdr = rel
                    with open(g, errors='replace') as fh:
                        txt = fh.read()
                    out = txt[:16000]
                    if rel.startswith('cpu/src/') and rel.endswith('.c'):
                        notes = _frame_cluster_notes(txt, _fn_stem(os.path.basename(g)), root=ROOT)
                        if notes:
                            out = out.rstrip('\n') + '\n\n' + '\n'.join(notes) + '\n'
                    return '%s\n%s' % (hdr, out)
        p = src_path(function)
        if p:
            rel = os.path.relpath(p, ROOT)
            with open(p, errors='replace') as fh:
                txt = fh.read()
            out = txt[:16000]
            notes = _frame_cluster_notes(txt, _fn_stem(os.path.basename(p)), root=ROOT)
            notes += call_constant_notes(p)
            if notes:
                out = out.rstrip('\n') + '\n\n' + '\n'.join(notes) + '\n'
            return '(C source, editable: %s)\n%s' % (rel, out)
        # not C: hand-written / harvested / generated assembly in cpu/gen (syscall trap stubs, kernel, crt0)
        name = _fn_stem(function).lstrip('_')
        g = os.path.join(ROOT, 'cpu', 'gen', name + '.asm')
        if os.path.exists(g):
            with open(g, errors='replace') as fh:
                return '(ASSEMBLY, %s)\n%s' % (os.path.relpath(g, ROOT), fh.read()[:16000])
        for g in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'gen', '*.asm'))):
            with open(g, errors='replace') as fh:
                t_ = fh.read()
            m = re.search(r'(?m)^_+%s:\s*$' % re.escape(name), t_)
            if m:
                head = ''.join(l for l in t_.splitlines(True)[:4] if l.startswith(';'))
                nxt = re.search(r'(?m)^\s*\.GLOBAL|^_\w+:', t_[m.end():])
                body = t_[m.start():m.end() + (nxt.start() if nxt else 2000)]
                return '(ASSEMBLY, %s, label %s)\n%s\n%s' % (os.path.relpath(g, ROOT), m.group(0).strip(), head, body[:4000])
        return 'no C or assembly source for %s (searched cpu/src/*.c and cpu/gen/*.asm)' % function

    def t_stock_disasm(self, function_or_address, length=None):
        is_addr = bool(re.fullmatch(r'(0x)?[0-9a-fA-F]{8}', str(function_or_address)))
        va = int(function_or_address, 16) if is_addr else stock_va(function_or_address)
        if va is None: return 'unknown function'
        nbytes = int(length) if length else 0
        if not nbytes:
            ext = None if is_addr else self._stock_extent(function_or_address)
            nbytes = min(max(b for _, b in ext) - va + 2, 0x400) if ext else 0x100
        lines = self._disasm('stock', va, va + max(2, nbytes))
        f, off = self._M.fn(va, False)
        if f is not None: lines = self._annotate_frame(lines, f, self._M.name.get(f))
        fn_name = self._M.name.get(f) if (is_addr and f is not None) else (None if is_addr else _fn_stem(function_or_address))
        hdr = ('%s %s:\n' % (fn_name, source_banner(fn_name))) if fn_name else ''
        return (hdr + '\n'.join(lines))[:12000]

    def t_candidate_asm(self, function):
        fn = _fn_stem(function).lstrip('_') if function else function
        p = os.path.join(ROOT, 'cpu', 'out', 'obj', fn + '.asm')
        sp = src_path(function)
        rel = os.path.relpath(sp, ROOT) if sp else None
        kind_note = '(C source, editable: %s)' % rel if rel else source_banner(fn)
        fh = os.path.join(ROOT, 'cpu', 'include', 'funcs.h')
        src_note = 'from last full build'
        if sp and (rel in self.touched or 'cpu/include/funcs.h' in self.touched):
            mtimes = [os.path.getmtime(sp)]
            if 'cpu/include/funcs.h' in self.touched and os.path.exists(fh):
                mtimes.append(os.path.getmtime(fh))
            src_mtime = max(mtimes)
            if not (os.path.exists(p) and os.path.getmtime(p) > src_mtime):
                chk = os.path.join(WORK, 'check_obj', fn + '.asm')
                if not (os.path.exists(chk) and os.path.getmtime(chk) >= src_mtime):
                    r = self.t_compile(fn)
                    if not r.startswith('compiles'):
                        return 'latest edit of %s does not compile:\n%s' % (fn, r)
                    cc = os.path.join(WORK, 'compile_check.asm')
                    if os.path.exists(cc) and not (os.path.exists(chk) and os.path.getmtime(chk) >= src_mtime):
                        p = cc
                    else:
                        p = chk
                else:
                    p = chk
                src_note = 'from latest edit'
        if not os.path.exists(p): return 'no fcc output for %s %s' % (fn, kind_note)
        with open(p, errors='replace') as fh_asm:
            lines = fh_asm.read().splitlines()
        code = [l for l in lines
                if not re.match(r'\s*\.(GLOBAL|IMPORT|PROGRAM|LIBRARY|SECTION|ALIGN|DEBUG|FILE|LINE)\b', l)]
        code = _annotate_fcc_delay_slots([hexify(l) for l in code])
        return ('%s (all numbers hex; FP = r14, SP = r15; %s)\n' % (kind_note, src_note) + '\n'.join(code))[:6000]

    def t_find(self, pattern):
        rc, out = sh(['grep', '-rnE', pattern, 'cpu/src', 'cpu/gen', 'cpu/include', '--include=*.c', '--include=*.asm', '--include=*.h'])
        return '\n'.join(out.splitlines()[:40]) or 'no matches in cpu/src (C), cpu/gen (asm) or cpu/include (headers)'

    def t_prototype(self, name):
        """the declaration of a name in ANY cpu/include header: function prototype, typedef (every
        form: `typedef struct N {..}`, `typedef struct {..} N;`, `typedef T N;`), macro, global"""
        out = []; n = re.escape(name)
        for h in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'include', '*.h'))):
            t = open(h, errors='replace').read(); code = A_mask(t); rel = os.path.relpath(h, ROOT)
            line = lambda i: t.count('\n', 0, i) + 1
            for m in re.finditer(r'typedef\s+(struct|union|enum)\s*(%s\s*)?\{' % n, code):
                end = code.find('}', m.end()); depth = 1; j = m.end()
                while j < len(code) and depth:                       # the matching brace (nested structs)
                    depth += {'{': 1, '}': -1}.get(code[j], 0); j += 1
                tail = re.match(r'\s*(\w+)\s*;', code[j:])
                if m.group(2) or (tail and tail.group(1) == name):
                    out.append('%s:%d:\n%s' % (rel, line(m.start()), t[m.start():j + (tail.end() if tail else 0)][:3000]))
            for m in re.finditer(r'(?m)^[^\n]*\b%s\b[^\n]*$' % n, code):
                s_ = m.group(0)
                if re.search(r'\b%s\s*\(' % n, s_) or re.match(r'\s*typedef\b', s_) or re.match(r'\s*#\s*define\s+%s\b' % n, s_) \
                        or re.search(r'\b%s\s*(\[[^\]]*\])?\s*;' % n, s_):
                    if not any(o.startswith('%s:%d:' % (rel, line(m.start()))) for o in out):
                        out.append('%s:%d: %s' % (rel, line(m.start()), t[m.start():m.end()].strip()))
        return '\n'.join(out)[:6000] or 'not declared in cpu/include/*.h (try find over cpu/src)'

    def t_bestiary(self, query):
        t = open(os.path.join(ROOT, 'BESTIARY.md'), errors='replace').read()
        secs = re.split(r'(?m)^## ', t)
        hits = [s for s in secs if query.lower() in s.lower()]
        return ('## ' + '\n## '.join(hits))[:10000] if hits else 'no bestiary section mentions %r' % query

    def _snapshot(self):
        rc, out = sh(['git', 'status', '--porcelain', '--untracked-files=no', '--', 'cpu/src', 'cpu/include'])
        return set(l[3:] for l in out.splitlines())

    def t_run_fixer(self, name, apply=False):
        if name not in FIXERS: return 'unknown fixer; available: ' + ', '.join(FIXERS)
        argv = ['python3', os.path.join(HERE, FIXERS[name][0])] + FIXERS[name][1:] + (['--apply'] if apply else [])
        rc, out = sh(argv, timeout=3600)
        tail = '\n'.join(out.splitlines()[-40:])
        if apply:
            self.touched |= self._snapshot()      # the tree was clean at start: every change is ours
            if 'cpu/include/funcs.h' in self.touched:
                protos = self._all_changed_prototypes()
                if protos:
                    self.changed_protos |= protos
                    tail += '\n' + self._format_proto_caller_report(protos)
        return tail

    def t_write_source(self, function, code):
        p = src_path(function)
        if not p: return 'no source file for %s' % function
        with open(p, errors='replace') as fh:
            t = fh.read()
        k = t.find('@end */')
        head = t[:k + len('@end */')] + '\n' if k >= 0 else ''
        if '@k10d' in code:
            m = re.match(r'\s*/\*[\s\S]*?@k10d[\s\S]*?@end\s*\*/\s*', code)
            if m:
                code = code[m.end():]
        if '@k10d' in code: return 'write only the code AFTER the header comment (#includes and the function)'
        new_full = head + code.lstrip('\n')
        rom_err = _check_new_writable_globals(t, new_full)
        if rom_err:
            return rom_err
        with open(p, 'w') as fh:
            fh.write(new_full)
        self.touched.add(os.path.relpath(p, ROOT))
        fn = _fn_stem(function).lstrip('_') if function else function
        try:
            return 'written. ' + self.t_check_compiled(fn)
        except Exception as e:
            return 'written. ' + self.t_compile(fn) + ' (call check failed: %s)' % e

    def t_edit_source(self, function, old, new):
        """replace ONE exact snippet of a function's source (old -> new) -- change a statement or an argument
        without rewriting (or even having seen) the rest of the function. Whitespace in `old` may differ."""
        p = src_path(function)
        if not p: return 'no source file for %s' % function
        with open(p, errors='replace') as fh:
            t = fh.read()
        k = t.find('@end */'); k = k + len('@end */') if k >= 0 else 0
        body = t[k:]
        n = body.count(old)
        if n == 1:
            body = body.replace(old, new)
        else:
            toks = old.split()
            rx = re.compile(r'\s*'.join(re.escape(x) for x in toks)) if toks else None
            ms = list(rx.finditer(body)) if rx else []
            if len(ms) != 1:
                if not ms:
                    first = toks[0] if toks else ''
                    near = [l.strip() for l in body.splitlines() if first and first in l][:5]
                    return ('`old` not found in %s%s' % (function, (' -- lines containing %r:\n  ' % first + '\n  '.join(near))
                                                         if near else ' (read_source shows the current code)'))
                return '`old` occurs %d times in %s: include more surrounding text so it is unique' % (len(ms), function)
            body = body[:ms[0].start()] + new + body[ms[0].end():]
        new_full = t[:k] + body
        rom_err = _check_new_writable_globals(t, new_full)
        if rom_err:
            return rom_err
        with open(p, 'w') as fh:
            fh.write(new_full)
        self.touched.add(os.path.relpath(p, ROOT))
        fn = _fn_stem(function).lstrip('_') if function else function
        try:
            return 'edited. ' + self.t_check_compiled(fn)
        except Exception as e:
            return 'edited. ' + self.t_compile(fn) + ' (call check failed: %s)' % e

    def t_revert_file(self, function):
        """restore one function's C file in cpu/src back to git HEAD, drop it from touched, and clear try_fix verdict."""
        raw = (function or '').strip()
        if not raw:
            return 'refused: revert_file requires a function name or cpu/src/.../*.c path'
        if '/' in raw or raw.endswith(('.c', '.h', '.asm', '.py')):
            cand = os.path.normpath(os.path.join(ROOT, raw)) if not os.path.isabs(raw) else os.path.normpath(raw)
            rel_raw = os.path.relpath(cand, ROOT)
            if not (rel_raw.startswith('cpu/src/') and rel_raw.endswith('.c') and os.path.isfile(cand)):
                return 'refused: revert_file only reverts C files under cpu/src (got %s)' % raw
            p = cand
        else:
            p = src_path(raw)
            if not p:
                return 'refused: no editable C file under cpu/src for %s' % raw
        rel = os.path.relpath(os.path.realpath(p), os.path.realpath(ROOT))
        if not (rel.startswith('cpu/src/') and rel.endswith('.c')):
            return 'refused: revert_file only reverts C files under cpu/src (got %s)' % rel
        rc, out = sh(['git', 'checkout', 'HEAD', '--', rel], cwd=ROOT)
        if rc != 0:
            return 'revert failed for %s: %s' % (rel, out.strip())
        self.touched.discard(rel)
        self.last_try_info = None
        return ('reverted %s to git HEAD, removed it from touched, and cleared the prior try_fix verdict. '
                'Call read_source(%r) to see the restored file.' % (rel, _fn_stem(raw) or raw))

    def t_frame_struct(self, function, first_local, last_local, apply=False):
        """pack a range of Ghidra frame locals into ONE contiguous struct in stock address order."""
        p = src_path(function)
        if not p:
            return 'no editable C source file for %s' % function
        with open(p, errors='replace') as fh:
            src_text = fh.read()
        new_text, report, err = _build_frame_struct(src_text, first_local, last_local, root=ROOT)
        if err:
            return 'frame_struct refused (%s): %s' % (os.path.relpath(p, ROOT), err)
        if not apply:
            return ('%s (dry run -- call frame_struct(..., apply=true) to write and compile)\n%s'
                    % (os.path.relpath(p, ROOT), report))
        with open(p, 'w') as fh:
            fh.write(new_text)
        self.touched.add(os.path.relpath(p, ROOT))
        fn = _fn_stem(function).lstrip('_') if function else function
        try:
            chk = self.t_check_compiled(fn)
        except Exception as e:
            chk = self.t_compile(fn) + ' (call check failed: %s)' % e
        return 'applied (%s).\n%s\n%s' % (os.path.relpath(p, ROOT), report, chk)

    _RANGES = None
    _VA_RANGES = None
    def _stock_extent(self, name):
        if Session._RANGES is None:
            Session._RANGES = {}
            Session._VA_RANGES = {}
            with open(os.path.join(HERE, 'data', 'stock_functions.tsv')) as fh:
                for line in fh:
                    if line.startswith('#'): continue
                    f = line.rstrip('\n').split('\t')
                    if len(f) >= 4:
                        rng = (int(f[1], 16), int(f[2], 16))
                        Session._RANGES.setdefault(f[3], []).append(rng)
                        Session._VA_RANGES.setdefault(int(f[0], 16), []).append(rng)
        va = stock_va(name)
        if va is not None and va in Session._VA_RANGES:
            return Session._VA_RANGES[va]
        return Session._RANGES.get(name)

    def t_check_compiled(self, function):
        """compile the function as it is NOW and line up the calls the compiled code makes against the calls the
        stock function makes (indirect calls named through the trace). Cheap (seconds): use it after every edit,
        before try_fix -- if the compiled call sequence does not now match stock where you meant to fix it, the
        edit did not do what you think."""
        import difflib
        fn = _fn_stem(function).lstrip('_') if function else function
        r = self.t_compile(fn)
        if not r.startswith('compiles'): return r
        with open(os.path.join(WORK, 'compile_check.asm'), errors='replace') as fh:
            asm = fh.read()
        m = re.search(r'(?m)^_%s:\s*$' % re.escape(fn), asm)
        body = asm[m.end():] if m else asm
        e = re.search(r'(?m)^_\w+:\s*$|^\s*\.END', body); body = body[:e.start()] if e else body
        cand = []
        for c in re.finditer(r'(?m)^\s*CALL(?:32)?(?::D)?\s+(@?\w+)', body):
            tgt = c.group(1); cand.append('(indirect %s)' % tgt.lstrip('@') if tgt.startswith('@') else tgt.lstrip('_'))
        ext = self._stock_extent(fn)
        if not ext: return 'compiles; no stock extent known for %s -- compiled calls: %s' % (fn, ', '.join(cand))
        stock = []
        for a, b in ext:
            loaded = {}                                      # register -> function named by the last ldi:32 into it
            for l in self._disasm('stock', a, b + 1):
                li = re.search(r'ldi:32 #0x[0-9a-f]+ <(\w+)>,(r\d+)', l)
                if li: loaded[li.group(2)] = li.group(1)
                mm = re.search(r'call(?::d)?\s+(\S+)', l)
                if not mm or 'call' not in l.split(':', 1)[-1].split()[0]: continue
                tr = re.search(r'-> ([\w.]+) \(\d+x\)', l); named = re.search(r'<(\w+)>', l)
                if tr: stock.append(tr.group(1) if not mm.group(1).startswith('@') else '(indirect -> %s)' % tr.group(1))
                elif mm.group(1).startswith('@'):
                    rg = mm.group(1).lstrip('@')
                    stock.append(loaded[rg] if rg in loaded else '(indirect %s)' % rg)
                else:
                    va = int(mm.group(1), 16) if re.fullmatch(r'0x[0-9a-f]+', mm.group(1)) else None
                    stock.append(self._M.name.get(va, mm.group(1)) if va else (named.group(1) if named else mm.group(1)))
        # earlier ldi:32 #fn,r12 + call @r12 pairs: the listing names the loaded function via <name>
        norm = lambda x: re.sub(r'^\(indirect -> (\w+)\)$', r'\1', x)
        sm = difflib.SequenceMatcher(None, [norm(x) for x in stock], [norm(x) for x in cand], autojunk=False)
        rows = ['calls in order -- stock (static, indirect calls named via the trace) | your compiled code']
        for op, i1, i2, j1, j2 in sm.get_opcodes():
            for k in range(max(i2 - i1, j2 - j1)):
                a = stock[i1 + k] if i1 + k < i2 else '-'; b = cand[j1 + k] if j1 + k < j2 else '-'
                rows.append('%s %-44s | %s' % ('  ' if op == 'equal' else '!=', a, b))
        # the instruction-level check: asmdiff on the freshly compiled (unlinked) object vs stock
        chk = os.path.join(WORK, 'check_obj'); os.makedirs(chk, exist_ok=True)
        with open(os.path.join(chk, fn + '.asm'), 'w') as fh:
            fh.write(asm)
        r_ = subprocess.run(['python3', os.path.join(HERE, 'asmdiff.py'), fn, '-v'], capture_output=True, text=True,
                            env=dict(ENV, ASMDIFF_OBJ=chk), cwd=ROOT, timeout=300)
        ad = (r_.stdout + r_.stderr).strip()
        # a branch-count difference is a missing / extra CONDITION -- show both sets so it can be located
        # (run 10: 'branches orig=7 rec=6 is just loop shape, no problem' -> a boot path broke twice)
        bm = re.search(r'branches orig=(\d+) rec=(\d+)', ad)
        if bm and bm.group(1) != bm.group(2):
            sb = []
            for a_, b_ in ext:
                for l in self._disasm('stock', a_, b_ + 1):
                    if re.search(r'=> if \(', l): sb.append('  ' + re.sub(r'\s+', ' ', l.strip())[:150])
            cb = []; last = ''
            for l in body.splitlines():
                s_ = l.strip()
                if re.match(r'CMP\b', s_): last = s_
                mb = re.match(r'(B(?:EQ|NE|LT|GE|LE|GT|C|NC|LS|HI|N|P|V|NV)(?:32)?(?::D)?)\s+(\w+)', s_)
                if mb: cb.append('  %-12s %-8s after %s' % (mb.group(1), mb.group(2), hexify(last) or '?'))
            ad = ('BRANCH COUNT DIFFERS (asmdiff, conditional + unconditional: stock %s, yours %s) -- a control-flow '
                  'difference, NOT loop shape. Compare the CONDITIONS below pair by pair (order may differ with code layout, '
                  'and beq/bne may swap with it): a condition stock does not test (e.g. a counter / bound) or one it tests '
                  'that yours lacks is a behaviour change. Restore stock\'s conditions before try_fix.\n'
                  'stock conditional branches, in order:\n%s\nyour compiled conditional branches, in order:\n%s\n\n%s'
                  % (bm.group(1), bm.group(2), '\n'.join(sb), '\n'.join(hexify(x) for x in cb), ad))
        ad = _annotate_asmdiff_dead_stores(ad, fn)
        return ('compiles.\n' + '\n'.join(rows)[:2500] +
                '\n\nINSTRUCTION-LEVEL (asmdiff: your compiled object vs stock; registers abstracted, fcc spills '
                'stripped; flags = width / arity / control-flow divergences):\n' + ad[:4500])

    def t_compile(self, function):
        p = src_path(function)
        if not p: return 'no source file'
        rel = os.path.relpath(p, ROOT)
        with open(p, errors='replace') as fh_src:
            cur_src = fh_src.read()
        head_src = _git_head_source(rel)
        rom_err = _check_new_writable_globals(head_src or '', cur_src)
        if rom_err:
            return 'COMPILE FAILED: ' + rom_err
        asm = os.path.join(WORK, 'compile_check.asm')
        w = lambda x: 'Z:' + x.replace('/', '\\')
        rc, out = sh(['bash', os.path.join(HERE, 'sfwine.sh'), '--out', asm, '--asm', '--',
                      os.path.join(ENV['SOFTUNE'], 'BIN', 'fcc911s.exe'), '-S', '-O1', '-KSIZE', '-B', '-KLONGADDRESS',
                      '-cpu', 'MB91F128', '-I', w(os.path.join(ROOT, 'cpu', 'include')), '-o', w(asm), w(p)], timeout=300)
        diags = [l for l in out.splitlines() if re.search(r'[EW]\d{4}[A-Z]:', l) and 'W1450B' not in l]
        if rc == 0:
            # a comparison that can never change the outcome under fcc's types (plain char is unsigned) is a
            # decompile type bug -- stock's compiler never emits one. Refused like a compile error.
            r2 = subprocess.run([os.path.join(HERE, 'type_limits.sh'), rel], capture_output=True,
                                text=True, cwd=ROOT)
            dead = [l for l in r2.stdout.splitlines() if 'Wtype-limits' in l]
            if dead:
                src = open(p, encoding='latin-1').read().split('\n')
                rows = []
                for l in dead[:10]:
                    m = re.match(r'[^:]+:(\d+):', l)
                    rows.append('  line %s: %s   (%s)' % (m.group(1), src[int(m.group(1)) - 1].strip(), l.split('warning: ')[-1])
                                if m else '  ' + l)
                return ('COMPILE FAILED: a comparison that is always true or always false (plain char is UNSIGNED in '
                        'fcc). Write the byte\'s unsigned value (`c == 0xd4`, not `c == -0x2c`), or `(ushort)s != '
                        '0xffff` for a halfword:\n' + '\n'.join(rows))
            if os.path.exists(asm):
                with open(asm, errors='replace') as asm_fh:
                    asm_txt = asm_fh.read()
                if re.search(r'(?m)^\s*\.SECTION\s+(?:DATA|INIT)\s*,', asm_txt) and not (
                    head_src and _find_writable_static_or_global_vars(head_src)
                ):
                    return ('COMPILE FAILED: REFUSED: fcc emitted a writable DATA/INIT section. '
                            + _ROM_GLOBAL_REASON)
                chk = os.path.join(WORK, 'check_obj')
                os.makedirs(chk, exist_ok=True)
                fn = _fn_stem(function).lstrip('_') if function else function
                with open(asm, 'rb') as src_fh, open(os.path.join(chk, fn + '.asm'), 'wb') as dst_fh:
                    dst_fh.write(src_fh.read())
        return ('compiles' if rc == 0 else 'COMPILE FAILED') + ('\n' + '\n'.join(diags[:20]) if diags else '')

    def t_uninit(self, function):
        p = src_path(function)
        rc, out = sh(['/home/memorai/fr30-toolchain/bin/fr30-elf-gcc', '-O2', '-std=gnu89', '-ffreestanding', '-funsigned-char',
                      '-fleading-underscore', '-fno-strict-aliasing', '-fwrapv', '-Wuninitialized', '-Wmaybe-uninitialized',
                      '-Wno-implicit-function-declaration', '-Wno-int-conversion', '-Wno-incompatible-pointer-types',
                      '-I', '/home/memorai/k10d-firmware-gnu/gnu-compat/include', '-I', 'cpu/include', '-c', p, '-o', '/dev/null'])
        hits = [l for l in out.splitlines() if 'uninitialized' in l]
        return '\n'.join(hits) or 'no uninitialised reads'

    def _frame_names(self, fstart, fname):
        """stock frame slot -> Ghidra name offset and the C local declared there. Ghidra names locals by
        their offset below the stack pointer at function ENTRY; FR `enter #n` sets r14 = (sp before enter)
        - 4, and the prologue may push registers before it, so name offset = pushed + 4 - disp."""
        lines = subprocess.run(['python3', os.path.join(HERE, 'frdis.py'), '%x' % fstart, '+0x40'],
                               capture_output=True, text=True, env=ENV, cwd=ROOT).stdout.splitlines()
        pushed = None; acc = 0
        for l in lines:
            ins = l.split(':', 1)[-1].strip()
            if ins.startswith('enter'): pushed = acc; break
            if re.match(r'st\s+\S+,@-r15', ins): acc += 4
            m = re.match(r'stm[01]\s+\(0x([0-9a-f]+)\)', ins)
            if m: acc += 4 * bin(int(m.group(1), 16)).count('1')
        if pushed is None: return None
        locs = []
        p = src_path(fname) if fname else None
        if p:
            body = A_mask(open(p, errors='replace').read())
            for m in re.finditer(r'\b(\w+)\s*\**\s*((?:a?[a-z]{1,3}Stack|local)_([0-9a-f]+))\s*(\[\s*(0x[0-9a-f]+|\d+)\s*\])?\s*;', body):
                ty, name, off = m.group(1), m.group(2), int(m.group(3), 16)
                n = int(m.group(5), 0) if m.group(5) else 1
                sz = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'byte': 1, 'short': 2, 'ushort': 2, 'uint16_t': 2,
                      'int16_t': 2}.get(ty, 4) * n
                if '*' in m.group(0).split(name)[0]: sz = 4 * n
                locs.append((off, sz, name))
        return pushed, locs

    def _annotate_frame(self, lines, fstart, fname):
        fn = self._frame_names(fstart, fname)
        if not fn: return lines
        pushed, locs = fn; out = []
        for l in lines:
            m = re.search(r'@\(r14,(-?(?:0x[0-9a-f]+|\d+))\)', l)
            if m and int(m.group(1), 0) < 0:
                k = pushed + 4 - int(m.group(1), 0)
                hit = next(('%s+0x%x' % (nm, off - k) if off != k else nm for off, sz, nm in locs if off >= k > off - sz), None)
                l += '      ; [frame name 0x%x = %s]' % (k, hit or 'no C local there')
            out.append(l)
        return out

    def t_try_fix(self):
        """rebuild with your edits and re-run the case to the failing step: did the lead move, vanish, or
        did the crash change? NOT final -- the session continues, your edits stay; revert or refine and try
        again. Costs ~3-5 minutes. Use it the moment you can name the wrong statement."""
        if not self.touched: return 'nothing written yet: edit_source / write_source (or run_fixer apply) first'
        g_ = self._guard_refusal('NOT RUN')
        if g_: return g_     # run 25: three attempts spent a ~4.5 minute try_fix each on the same NULL guard
        edit_sig = self._edit_sig()
        t0 = time.time()
        code_before = touched_code(self.touched)
        bin_mtime = os.path.getmtime(CAND_BIN) if os.path.exists(CAND_BIN) else None
        ok, errs, tail = build()
        # only a freshly linked image says anything about the edit's code
        fresh = ok and os.path.exists(CAND_BIN) and os.path.getmtime(CAND_BIN) != bin_mtime
        code_after = touched_code(self.touched) if fresh else None
        if code_before and code_after and code_before == code_after:
            self.last_try_info = {'sig': edit_sig, 'verdict': 'no_code_change', 'reason': 'identical machine code'}
            return ('NO EFFECT -- NOT RUN: your edit compiles to byte-identical machine code for %s (compared with the '
                    'build before it), so the run cannot change. The C you rewrote already does what stock does there; '
                    'the difference is elsewhere -- in a callee, in the data it reads, or earlier. Compare the stock '
                    'disassembly with candidate_asm before editing again.' % ', '.join(sorted(code_after)))
        if build_infra_failure(ok, errs, tail):
            return ('BUILD INFRASTRUCTURE FAILURE -- NOT your code: the wine assembler (FASM) timed out twice, '
                    'with no compile error in your edit. Run try_fix again; nothing to change.')
        if not ok:
            self.last_try_info = {'sig': edit_sig, 'verdict': 'build_failed', 'reason': 'build failed'}
            return 'BUILD FAILED -- fix the code: %s' % (errs[:6] or tail[-800:])
        ct = os.path.join(WORK, 'try_case.etr')
        scr = self.case.get('screen_sig')
        if self.case.get('is_boot_gate'):
            rc_b, out_b = boot_trace(CAND_BIN, ct)
            r = dict(out=out_b[-4000:], badpc='[BADPC]' in out_b, settled=(rc_b == 0))
        else:
            r = run_scenario(self.case['script'], os.path.join(WORK, 'try'), trace=ct, frames=ct + '.frames' if scr else None)
        tmap = snapshot_map(ct)
        rc, diff = sh(['python3', os.path.join(HERE, 'etr.py'), 'diff', self.case['stock'], ct, '--ctx', '4', '--deref', '--timing'], timeout=3600,
                      env=dict(ENV, ETR_MAP=tmap))
        crash = crash_of(r['out'])
        # the baseline is ALWAYS the case's original run (before any edit), never the previous try: run 10 got
        # 'VERDICT: better' for going back to the unedited code, compared with its own crashing try
        orig_diff = self.case.get('diff_orig') or self.case['diff']
        before = [l for l in summary_lines(orig_diff) if l.startswith('t')]
        after = [l for l in summary_lines(diff) if l.startswith('t')]
        lead = (self.case.get('contexts') or [None])[0]       # a screen case can have no diverging task context
        out = ['try_fix (%.0f s): build OK; case re-run %s  [compared with the ORIGINAL run, before any edit]' % (time.time() - t0,
               'CRASHED: ' + crash['text'].splitlines()[0] if crash else 'did NOT crash')]
        out.append('was crash before: %s' % ('yes' if self.case.get('crash') else 'no'))
        worse, better, changed, diff_rows = _compare_task_diffs(orig_diff, diff)
        newly = beyond_screen_frontier(self.case, diff, worse, self)
        if newly:
            worse = [c for c in worse if c not in newly]
            out.append('%s: NEWLY REACHED, not a regression -- they diverge only after the point where stock showed '
                       'screen %d, which the original candidate never reached. Your edit got further; these are the '
                       'next differences.' % (', '.join(sorted(newly)), self.case['screen_sig'][0]))
        changed_ctxs = {ctx for ctx, _, _, _ in diff_rows}
        for ctx, verdict, b, a in diff_rows:
            out.append('%s%s: %s\n   before: %s\n   after:  %s' % (ctx, ' (THE LEAD context)' if ctx == lead else '', verdict,
                                                         ' | '.join(x[len(ctx) + 2:] for x in b) or 'identical',
                                                         ' | '.join(x[len(ctx) + 2:] for x in a) or 'IDENTICAL'))
        if lead and lead not in changed_ctxs:
            b = [l for l in before if l.startswith(lead + ':')]
            a = [l for l in after if l.startswith(lead + ':')]
            if b:
                out.append('%s (THE LEAD context): UNCHANGED -- still diverges at the same point:\n   %s'
                           % (lead, ' | '.join(x[len(lead) + 2:] for x in a)))
        # For screen cases (where call-names+r4 often match while live r5..r7 args diverge),
        # compare live-arg divergence indices against the original baseline so multi-bug progress
        # is visible even if the first fix temporarily changes more pixels.
        live_better = []; live_worse = []
        if scr:
            orig_cand = self.case.get('cand_orig') or self.case['cand']
            orig_map = self.case.get('cand_map_orig') if 'cand_map_orig' in self.case else self.case.get('cand_map')
            if 'orig_live_arg_div' not in self.case:
                self.case['orig_live_arg_div'] = self._live_arg_divs(cand_path=orig_cand, cand_map=orig_map)
            orig_live = self.case.get('orig_live_arg_div') or {}
            after_live = self._live_arg_divs(ctxs=sorted(orig_live.keys()) if orig_live else None,
                                             cand_path=ct, cand_map=tmap)
            for ctx in sorted(set(orig_live) | set(after_live)):
                if ctx in changed_ctxs:
                    continue
                bi, ai = orig_live.get(ctx), after_live.get(ctx)
                if bi == ai:
                    continue
                if bi is not None and (ai is None or ai > bi):
                    live_better.append((ctx, bi, ai))
                    out.append('%s: live-arg divergence %s' % (
                        ctx, ('RESOLVED (was #%d)' % bi) if ai is None else ('MOVED LATER (#%d -> #%d)' % (bi, ai))))
                else:
                    live_worse.append((ctx, bi, ai))
                    out.append('%s: live-arg divergence %s' % (
                        ctx, ('NEW (#%d, was identical)' % ai) if bi is None else ('MOVED EARLIER (#%d -> #%d)' % (bi, ai))))
        if worse:
            out.insert(1, 'VERDICT: WORSE -- %s now diverge EARLIER than before (or newly). The edit broke a path that '
                          'worked; the judge will reject it. Check it with check_compiled (did a branch/condition get '
                          'lost?) and fix that before anything else.' % ', '.join(worse))
        elif better:
            out.insert(1, 'VERDICT: better -- %s moved later or match stock now.' % ', '.join(better))
        if scr:
            import frames as FR
            sd = (self.case.get('stock')) + '.frames'
            orig_frames = (self.case.get('cand_orig') or self.case['cand']) + '.frames'
            now = screen_sig(sd, ct + '.frames')
            now_missing = _sig_missing(now)
            scr_missing = _sig_missing(scr)
            chg_txt = (FR.compare_change(sd, orig_frames, ct + '.frames', now[0])
                       if (now is not None and not now_missing and not scr_missing and now[0] == scr[0]) else None)
            if now is None:
                sv = 'SCREEN FIXED: every screen now matches stock'
            elif now_missing and (now[0] < scr[0] or (now[0] == scr[0] and not scr_missing)):
                if now[0] < scr[0]:
                    sv = ('SCREEN REGRESSION: candidate never shows screen %d: it stopped drawing '
                          '(hang/crash; before, the first difference was screen %d)' % (now[0], scr[0]))
                else:
                    sv = ('SCREEN REGRESSION: candidate never shows screen %d: it stopped drawing '
                          '(hang/crash; before, screen %d differed in %d pixels)' % (now[0], scr[0], scr[1]))
            elif now_missing and now[0] == scr[0] and scr_missing:
                sv = 'SCREEN unchanged: candidate still never shows screen %d' % now[0]
            elif now[0] > scr[0]:
                if now_missing:
                    sv = ('SCREEN progress: screen %d now matches; candidate then never shows screen %d '
                          '(stopped drawing)' % (scr[0], now[0]))
                else:
                    sv = 'SCREEN progress: screen %d now matches; the first differing screen is now %d' % (scr[0], now[0])
            elif now[0] < scr[0]:
                sv = 'SCREEN REGRESSION: screen %d now differs (before, the first difference was screen %d)' % (now[0], scr[0])
            elif scr_missing:
                sv = 'SCREEN progress: screen %d now appears, differing in %d pixels (before, candidate never showed it)' % (now[0], now[1])
            elif now[1] < scr[1]:
                sv = 'SCREEN progress: screen %d still differs, in %d pixels (was %d)' % (now[0], now[1], scr[1])
            elif not worse and not live_worse and live_better:
                first_ctx = live_better[0][0]
                mv_desc = ', '.join('%s #%d->%s' % (c_, bi_, ('match' if ai_ is None else '#%d' % ai_))
                                    for c_, bi_, ai_ in live_better)
                sv = ('PARTIAL PROGRESS (task live-arg divergence moved later: %s; a second screen bug remains): '
                      'screen %d currently differs in %d pixels (was %d) -- keep this edit and look for the second '
                      'bug (run diff_detail(%r) on this trace; judge still requires screen %d to improve before submitting).'
                      % (mv_desc, now[0], now[1], scr[1], first_ctx, now[0]))
            elif now[1] == scr[1]:
                sv = 'SCREEN unchanged: screen %d differs in exactly the same %d pixels -- the edit did not touch what is drawn' % (now[0], now[1])
            else:
                sv = 'SCREEN REGRESSION: screen %d differs in MORE pixels (%d, was %d)' % (now[0], now[1], scr[1])
            if isinstance(chg_txt, str) and chg_txt:
                out.insert(1, chg_txt)
            out.insert(1, sv)
            if now is not None:
                out.append(FR.describe(sd, ct + '.frames')[1][:2500])
        if not changed and not scr: out.append('no task context changed: the edit had no effect on the divergence')
        was_crash = bool(self.case.get('crash'))
        # a long chain of bugs leaves the screen unchanged until the last one is fixed: an edit that moves
        # THIS case's lead task later (or makes it match stock) with no task regressed is progress
        lead = (self.case.get('contexts') or [None])[0]
        lead_moved = ('%s moved later or now matches stock' % lead) if (lead in better and not worse) else ''
        if lead_moved:
            out.insert(1, 'VERDICT: TRACE PROGRESS -- the case\'s lead task %s moved later (or matches stock) and nothing '
                          'regressed: you can submit this edit even though the screen is unchanged; the judge accepts '
                          'it on the trace, and the next case continues from the new divergence.' % lead)
        if scr:
            if crash and not was_crash:
                v_kind, v_reason = 'crashed', 'CRASHED: ' + crash['text'].splitlines()[0]
            elif worse:
                v_kind, v_reason = 'worse', 'task context regression: ' + ', '.join(worse)
            elif now is None:
                v_kind, v_reason = 'fixed', 'all screens match stock'
            elif now_missing and (now[0] < scr[0] or (now[0] == scr[0] and not scr_missing)):
                v_kind, v_reason = 'worse', sv
            elif now_missing and now[0] == scr[0] and scr_missing:
                v_kind, v_reason = ('better', 'TRACE PROGRESS (screen unchanged): ' + lead_moved) if lead_moved else ('unchanged', sv)
            elif now[0] < scr[0] or (now[0] == scr[0] and not scr_missing and now[1] > scr[1]):
                v_kind, v_reason = 'worse', sv
            elif now[0] == scr[0] and not scr_missing and now[1] == scr[1]:
                v_kind, v_reason = ('better', 'TRACE PROGRESS (screen unchanged): ' + lead_moved) if lead_moved else ('unchanged', sv)
            else:
                v_kind, v_reason = 'better', sv
        else:
            if worse:
                v_kind, v_reason = 'worse', 'task context regression: ' + ', '.join(worse)
            elif crash and not was_crash:
                v_kind, v_reason = 'crashed', 'CRASHED: ' + crash['text'].splitlines()[0]
            elif crash and was_crash:
                prev_crash_line = (self.case['crash'].get('text') or '').splitlines()[0]
                if not better and before == after and crash['text'].splitlines()[0] == prev_crash_line:
                    v_kind, v_reason = 'crashed', 'same crash and unchanged divergence'
                else:
                    v_kind, v_reason = 'better', 'crash or divergence moved'
            elif better or was_crash:
                v_kind, v_reason = 'better', 'divergence moved later or crash resolved'
            elif before == after:
                v_kind, v_reason = 'unchanged', 'no task context changed: the edit had no effect on the divergence'
            else:
                v_kind, v_reason = 'changed', 'divergence details changed'
        self.last_try_info = {'sig': edit_sig, 'verdict': v_kind, 'reason': v_reason}
        self.last_try = diff
        # from now on every tool (compare_call, call_site, align, effects, ...) reads THIS run's trace
        self.case.setdefault('cand_orig', self.case['cand']); self.case.setdefault('diff_orig', self.case['diff'])
        self.case.setdefault('cand_map_orig', self.case.get('cand_map'))
        self.case['cand'] = ct; self.case['diff'] = diff; self.case['cand_map'] = tmap
        self._first_div_cache.clear()
        for k_ in [k_ for k_ in vars(self) if k_.startswith('_ict_')]: delattr(self, k_)
        out.append('(the tools now read THIS run\'s trace: compare_call / call_site / align / diff_detail show the '
                   'candidate as it is with your edit)')
        if crash:
            crash_parts = [
                '\nNEW CRASH:\n%s\npc is in the candidate build of %s%s.' % (
                    crash['text'], crash['pc_fn'],
                    ' (a bare ret stub: entered with a bad rp)' if crash.get('bare') else '',
                )
            ]
            csrc = _format_crash_source(self, crash, max_chars=2400)
            if csrc:
                crash_parts.append(csrc)
            try:
                ctx_, tail_ = crash_tail(ct)
                if tail_:
                    tail_lines = tail_.splitlines()
                    if len(tail_lines) > 14:
                        tail_ = (tail_lines[0] + '\n... (%d earlier omitted)\n' % (len(tail_lines) - 13)
                                 + '\n'.join(tail_lines[-12:]))
                    crash_parts.append('Last calls/returns of %s before the crash:\n%s' % (ctx_, tail_))
            except Exception as e_:
                crash_parts.append('(crash tail failed: %s)' % e_)
            crash_block = '\n'.join(crash_parts)
        else:
            crash_block = ''
        # where each changed task context now first diverges -- the next lead if this one moved
        now_lines = []
        for l in summary_lines(diff):
            if l.startswith('t') and 'first' in l and l not in before:
                now_lines.append('now: ' + l[:300])
        if not crash_block:
            return '\n'.join(out + now_lines)[:6000]
        full = '\n'.join(out + [crash_block] + now_lines)
        if len(full) <= 6000:
            return full
        pre = '\n'.join(out)
        post = '\n'.join(now_lines)
        reserve = min(len(crash_block), 4200)
        pre_budget = max(400, 6000 - reserve - (len(post) + 2 if post else 0) - 36)
        if len(pre) > pre_budget:
            pre = pre[:pre_budget] + '\n... [diff truncated for crash]'
        pieces = [pre, crash_block[:reserve]]
        if post:
            pieces.append(post)
        return '\n'.join(pieces)[:6000]

    def t_restore_rejected(self, attempt):
        """re-apply the edit an earlier attempt submitted and the judge rejected (saved as a patch), to build on it.
        attempt = this run's attempt number, or a saved patch name from the case memory"""
        a_ = str(attempt)
        patch = (os.path.join(CASE_MEM, a_) if a_.endswith('.patch') else os.path.join(WORK, 'rejected_att%d.patch' % int(a_)))
        if not os.path.exists(patch) or not open(patch).read().strip(): return 'no saved patch for attempt %s' % attempt
        rc, out = sh(['git', 'apply', '--whitespace=nowarn', patch])
        if rc != 0: return 'git apply failed: %s' % out[:600]
        files = re.findall(r'(?m)^\+\+\+ b/(\S+)', open(patch).read())
        self.touched |= set(files)
        res = ['re-applied attempt %s: %s' % (attempt, ', '.join(files))]
        for f in files:
            if f.endswith('.c'): res.append(self.t_check_compiled(os.path.basename(f)[:-2])[:3000])
        if 'cpu/include/funcs.h' in files:
            protos = self._extract_proto_names(open(patch, errors='replace').read()) | self._all_changed_prototypes()
            if protos:
                self.changed_protos |= protos
                res.append(self._format_proto_caller_report(protos))
        return '\n'.join(res)

    @staticmethod
    def _extract_proto_names(diff_text):
        """Extract function names whose prototype lines were added/removed in a funcs.h diff."""
        names = set()
        in_funcs_h = ('diff --git' not in diff_text)
        for line in diff_text.splitlines():
            if line.startswith('diff --git '):
                in_funcs_h = 'cpu/include/funcs.h' in line
                continue
            if not in_funcs_h:
                continue
            if line.startswith(('+++', '---', '@@')):
                continue
            if line.startswith(('+', '-')):
                body = A_mask(line[1:]).strip()
                m = re.match(r'^[\w\s\*]+?\b([A-Za-z_]\w*)\s*\(', body)
                if m and m.group(1) not in ('if', 'for', 'while', 'switch', 'return', 'sizeof'):
                    names.add(m.group(1))
        return names

    def _all_changed_prototypes(self):
        """All function names whose prototype in cpu/include/funcs.h changed in this session."""
        names = set(self.changed_protos)
        if 'cpu/include/funcs.h' in self.touched:
            rc, out = sh(['git', 'diff', 'HEAD', '--', 'cpu/include/funcs.h'], cwd=ROOT)
            if rc == 0 and out:
                names |= self._extract_proto_names(out)
        return names

    def _find_callers(self, name):
        """Return sorted [(rel_path, fn_stem, [(lineno, line_text), ...])] for C files calling `name(...)`."""
        rx = re.compile(r'\b%s\s*\(' % re.escape(name))
        callers = []
        src_glob = os.path.join(ROOT, 'cpu', 'src', '*', '*.c')
        for p in sorted(glob.glob(src_glob)):
            fn_stem = os.path.basename(p)[:-2]
            if fn_stem == name:
                continue
            with open(p, errors='replace') as fh:
                raw = fh.read()
            masked = A_mask(raw)
            hits = []
            raw_lines = raw.splitlines()
            for idx, ml in enumerate(masked.splitlines()):
                if rx.search(ml):
                    hits.append((idx + 1, raw_lines[idx].strip()))
            if hits:
                callers.append((os.path.relpath(p, ROOT), fn_stem, hits))
        return callers

    def _check_prototype_callers(self, names):
        """Compile every caller of every function in `names`; return (total_checked, failures)."""
        checked = set()
        failures = []
        for name in sorted(names):
            for rel, fn_stem, hits in self._find_callers(name):
                key = (name, fn_stem)
                if key in checked:
                    continue
                checked.add(key)
                r = self.t_compile(fn_stem)
                if not r.startswith('compiles'):
                    failures.append((name, rel, fn_stem, hits, r))
        return len(checked), failures

    def _format_proto_caller_report(self, names):
        total, failures = self._check_prototype_callers(names)
        if not failures:
            return 'caller check (%s): all %d caller(s) compile cleanly.' % (', '.join(sorted(names)), total)
        lines = ['CALLER COMPILE FAILURES (%d of %d caller(s) broken by prototype change):' % (len(failures), total)]
        for pname, rel, fn_stem, hits, err in failures:
            call_desc = '; '.join('L%d: %s' % (ln, txt[:140]) for ln, txt in hits[:4])
            if len(hits) > 4:
                call_desc += ' (+%d more)' % (len(hits) - 4)
            lines.append('  - %s (%s) calling %s [%s]\n    %s' % (fn_stem, rel, pname, call_desc, err[:350]))
        return '\n'.join(lines)

    def t_set_prototype(self, name, prototype):
        """replace a function's prototype in cpu/include/funcs.h (needed when a fix adds or changes
        parameters: the definition must match its declaration) and compile every caller of `name`."""
        proto = prototype.strip()
        if not proto.endswith(';'): proto += ';'
        if not re.search(r'\b%s\s*\(' % re.escape(name), proto): return 'the prototype must declare %s' % name
        fh = os.path.join(ROOT, 'cpu', 'include', 'funcs.h')
        with open(fh, errors='replace') as fp:
            t_ = fp.read()
        if re.search(r'(?m)^\s*#\s*define\s+%s\b' % re.escape(name), t_):
            return ('%s is a #define in funcs.h for a C library routine (lib911, which the build links). Stock calls '
                    'the SAME code: the stock catalog names lib911 routines by their own names (stock 0x10545108 IS '
                    'memcmp, 0x105452fc IS strlen, ...; scripts/data/lib911_in_stock.tsv), so a call to memcmp in the '
                    'candidate and to compare_byte_arrays in stock is one routine, not a divergence. Do not replace '
                    'it with a function.' % name)
        # a declaration may span lines (long parameter lists), but never runs into a preprocessor line: a
        # #define of the name has no ';', and [^;]* would otherwise swallow every line up to the next ';'
        rx = re.compile(r'(?m)^(?!\s*#)[^\n;]*\b%s\s*\((?:[^;\n]|\n(?!\s*#))*\);[^\n]*$' % re.escape(name))
        hits = rx.findall(t_)
        if len(hits) != 1: return '%d prototype lines for %s in funcs.h; expected exactly 1' % (len(hits), name)
        with open(fh, 'w') as fp:
            fp.write(rx.sub(lambda m: proto, t_, count=1))
        self.touched.add('cpu/include/funcs.h')
        self.changed_protos.add(name)
        parts = ['funcs.h: %s  ->  %s' % (hits[0].strip(), proto)]
        if src_path(name):
            parts.append(self.t_compile(name))
        parts.append(self._format_proto_caller_report({name}))
        return '\n'.join(parts)

    def _guard_refusal(self, verb):
        """'' or the refusal for edits that add a test their stock function does not make (added_guards)"""
        guards = []
        for f in sorted(x for x in self.touched if x.endswith('.c')):
            if not os.path.exists(os.path.join(ROOT, f)): continue
            rc_, head = sh(['git', 'show', 'HEAD:' + f])
            if rc_ != 0 or not isinstance(head, str): continue
            g_ = added_guards(f, head, open(os.path.join(ROOT, f), encoding='latin-1').read())
            if g_: guards.append(g_)
        if not guards: return ''
        return ('%s: your edit adds a check stock does not make:\n  ' % verb + '\n  '.join(guards) +
                '\nA guard (NULL / zero / range test) that stock lacks hides the symptom: stock runs this code '
                'unguarded because in stock the value is never bad. The bug is where the bad value comes from '
                '-- find who passed or stored it (last_writer, compare_args, align on the caller) and fix that. '
                'Revert the guard (revert_file or edit_source).')

    def t_keep_side_fix(self, function, summary, stock_evidence):
        """bank an edit that is RIGHT against stock but is not this case's blocker (its try_fix showed no
        improvement, so submit refuses it). It must be the only changed file; the boot regression gate must
        pass on it; stock_evidence must cite the stock instructions (addresses) that show the C was wrong.
        It is committed on its own and the session goes on from the new HEAD."""
        p = src_path(function)
        if not p: return 'no C file for %s' % function
        rel = os.path.relpath(p, ROOT)
        changed = [f for f in sorted(self.touched)
                   if sh(['git', 'diff', '--quiet', 'HEAD', '--', f], cwd=ROOT)[0] != 0]
        if changed != [rel]:
            return ('NOT KEPT: a side fix must be the only changed file (changed now: %s). Revert the others '
                    '(revert_file) or bank them one at a time.' % (', '.join(changed) or 'nothing'))
        if not re.search(r'0x10[0-9a-fA-F]{6}', stock_evidence or ''):
            return ('NOT KEPT: stock_evidence must quote the stock instructions (with their addresses, from '
                    'stock_disasm) that show what stock does where the C differed.')
        r = self.t_compile(function)
        if not r.startswith('compiles'): return 'NOT KEPT: does not compile: %s' % r[:400]
        ok_b, errs, tail = build()
        if not ok_b: return 'NOT KEPT: build failed: %s' % (errs[:4] or tail[-400:])
        ok, g = gate()
        if not ok:
            return ('NOT KEPT: the boot regression gate fails with it (settled %s, share %.2f%%, badpc %s, '
                    'diverging %s) -- not as harmless as it looks' % (g['settled'], g['stock_share'], g['badpc'],
                                                                      g['diverging'][:3]))
        msg = ('%s: %s\n\n%s\n\nStock evidence:\n%s\n\nSide fix banked by divergence_harness: right against stock but '
               'not the blocker of the case it was found on (scenario step %s, %s); boot regression gate passed.'
               % (function, summary.split('.')[0][:60], summary, stock_evidence, self.case.get('step'),
                  self.case.get('step_text')))
        sh(['git', 'add', rel], cwd=ROOT); sh(['git', 'commit', '-q', '-m', msg], cwd=ROOT)
        self.touched.discard(rel)
        log('  SIDE FIX KEPT:', function, summary[:150])
        return ('KEPT: %s committed as a side fix (boot gate passed). It is HEAD now; carry on with the case -- '
                'the screen lead is unchanged by it.' % function)

    def t_submit(self, class_id, summary, evidence):
        if not self.touched or not self._has_net_diff():
            return ('NOT SUBMITTED: you have not changed anything (or reverted back to HEAD) -- the judge would '
                    'rebuild the same candidate and reject it. Make your best fix (edit_source / write_source), '
                    'try_fix it, then submit.')
        blocked = self._try_fix_blocks_submit()
        if blocked:
            return ('NOT SUBMITTED: your last try_fix on these exact edits showed no improvement (%s) and '
                    'nothing changed since -- the judge would reject it and spend the attempt. '
                    'Revise or revert your edit and try_fix again. If the edit is RIGHT against stock but '
                    'simply not this case\'s blocker, bank it with keep_side_fix (one file, with the stock '
                    'instructions as evidence) so it is not lost, then carry on.' % blocked)
        bad = []
        for f in sorted(x for x in self.touched if x.endswith('.c')):
            r = self.t_compile(os.path.basename(f)[:-2])
            if not r.startswith('compiles'): bad.append('%s: %s' % (f, r[:400]))
        if bad:
            return ('NOT SUBMITTED: edited files do not compile -- fix them first (a changed signature needs '
                    'set_prototype too):\n' + '\n'.join(bad))
        g_ = self._guard_refusal('NOT SUBMITTED')
        if g_: return g_
        protos = self._all_changed_prototypes()
        if protos:
            _, pfail = self._check_prototype_callers(protos)
            if pfail:
                lines = ['NOT SUBMITTED: caller(s) of changed prototype(s) do not compile -- update them first:']
                for pname, rel, fn_stem, hits, err in pfail:
                    call_desc = '; '.join('L%d: %s' % (ln, txt[:140]) for ln, txt in hits[:4])
                    lines.append('  - %s (%s) calling %s [%s]\n    %s' % (fn_stem, rel, pname, call_desc, err[:350]))
                return '\n'.join(lines)
        self.submitted = dict(class_id=class_id, summary=summary, evidence=evidence)
        return 'submitted; the driver will rebuild and judge it'

    _LINK_CACHE = {}

    def _link_logs(self):
        """(stock log, candidate log) with the link traffic of this case's script: the case's own trace runs
        when they logged it (same run as the traces, so main icounts index the traces), else two fresh runs"""
        import linkdiff
        sl, cl = self.case.get('stock_link'), self.case.get('cand_link')
        if sl and cl and all(os.path.exists(x) and linkdiff.load_pairs(x) for x in (sl, cl)):
            return sl, cl, True
        if not os.path.exists(CAND_BIN): return None, None, False
        key = ('runs', os.path.getmtime(CAND_BIN), tuple(self.case['script']))
        if key not in Session._LINK_CACHE:
            logs = []
            for tag, img in (('stock', STOCK_BIN), ('cand', CAND_BIN)):
                prefix = os.path.join(WORK, 'linkdiff_' + tag)
                run_scenario(self.case['script'], prefix, image=img, extra_env=LINKLOG_ENV)
                logs.append(prefix + '.log')
            Session._LINK_CACHE[key] = tuple(logs)
        return Session._LINK_CACHE[key] + (False,)

    def t_link_diff(self):
        """the main<->companion link at MESSAGE level, stock vs the current candidate build, over this case's
        script: per-type counts both ways and the first message that differs. A command the candidate never
        sends (or a report it never gets) surfaces at call level only tasks later as an unrelated branch."""
        import io, contextlib, linkdiff
        sl, cl, _ = self._link_logs()
        if not sl: return 'no candidate build yet'
        key = ('diff', sl, os.path.getmtime(sl), cl, os.path.getmtime(cl))
        if key in Session._LINK_CACHE: return Session._LINK_CACHE[key]
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            linkdiff.compare(linkdiff.load_pairs(sl), linkdiff.load_pairs(cl), ctx=4)
        out = buf.getvalue()[:6000] or 'no link traffic logged (is the companion model on?)'
        Session._LINK_CACHE[key] = out
        return out

    def _call_at_ic(self, side, ic):
        """(context, call index, function name) of the last call starting at or before main icount ic, over
        all contexts: the code running when the main wrote a link byte"""
        import bisect
        best = None
        for ctx, seq in self._seq(side).items():
            if not seq: continue
            i = bisect.bisect_right(seq, ic, key=lambda e: e[2][0]) - 1
            if i >= 0 and (best is None or seq[i][2][0] > best[3]):
                best = (ctx, i, seq[i], seq[i][2][0])
        if not best: return None
        return best[0], best[1], self._fn_name(best[2])

    def _fn_name(self, e):
        self._M = maps_for(self.case.get('cand_map'))
        return self._M.name.get(e[0], '0x%x' % e[0]) if e[0] is not None else '0x%x' % e[2][3]

    def _calls_between(self, side, lo, hi):
        """Counter of function names called (any context) with lo < main icount <= hi"""
        import bisect, collections
        cnt, where = collections.Counter(), {}
        for ctx, seq in self._seq(side).items():
            i = bisect.bisect_right(seq, lo, key=lambda e: e[2][0])
            while i < len(seq) and seq[i][2][0] <= hi:
                n = self._fn_name(seq[i]); cnt[n] += 1; where.setdefault(n, (ctx, i)); i += 1
        return cnt, where

    def t_lag(self, context, upto=0, top=6):
        """WHERE A TASK FALLS BEHIND STOCK IN TIME. Matches the context's calls by name (stock vs candidate) up to
        call #upto (default: its first divergence), computes the candidate's lag (its icount minus stock's) at
        each matched call, and reports the calls where the lag JUMPS the most -- with what ran in other contexts
        in that gap in each build. A task that reaches a wait later than in stock reorders every wake-up after
        it (the kernel-delay bug of 4720652b: t21 slept 40 ticks instead of 1)."""
        import difflib, collections
        S = self._seq('stock').get(context) or []; C = self._seq('candidate').get(context) or []
        if not S or not C: return 'no calls in %s on one side' % context
        n = int(upto) if upto else 0
        if not n:
            m_ = re.search(r'^%s: .*first divergence at call #(\d+)' % re.escape(context), self.case.get('diff') or '', re.M)
            n = int(m_.group(1)) + 1 if m_ else min(len(S), len(C))
        # difflib's matcher is quadratic: align at most LAG_WINDOW calls before #upto, not the whole history
        # (an unbounded call at upto=4106850 ran 9 hours at 37 GB, d-12-13)
        so_ = max(0, n - LAG_WINDOW); co_ = max(0, so_ - 50)     # call numbers printed below are absolute
        S = S[so_:n]; C = C[co_:n + 50]
        sn = [self._fn_name(e) for e in S]; cn = [self._fn_name(e) for e in C]
        sm = difflib.SequenceMatcher(None, sn, cn, autojunk=False)
        pairs = [(i + k, j + k) for i, j, sz in sm.get_matching_blocks() for k in range(sz)]
        if len(pairs) < 2: return 'too few matching calls in %s' % context
        jumps = []
        for (i0, j0), (i1, j1) in zip(pairs, pairs[1:]):
            l0 = C[j0][2][0] - S[i0][2][0]; l1 = C[j1][2][0] - S[i1][2][0]
            jumps.append((l1 - l0, i0, j0, i1, j1))
        jumps.sort(reverse=True)
        def others(side, lo, hi):
            cnt = collections.Counter()
            for ctx, q in self._seq(side).items():
                if ctx == context: continue
                import bisect
                a = bisect.bisect_right(q, lo, key=lambda e: e[2][0]); b = bisect.bisect_right(q, hi, key=lambda e: e[2][0])
                if b > a: cnt[ctx] = b - a
            return ', '.join('%s %d calls' % x for x in cnt.most_common(4)) or 'nothing traced'
        out = ['%s: candidate lag behind stock at matched calls (icount; the trace records time in steps of ~64K):' % context,
               '  at the first matched call (#%d): %+d; at #%d: %+d' % (so_ + pairs[0][0], C[pairs[0][1]][2][0] - S[pairs[0][0]][2][0], so_ + pairs[-1][0],
                                                              C[pairs[-1][1]][2][0] - S[pairs[-1][0]][2][0]),
               'LARGEST LAG JUMPS (the candidate spent this much MORE time than stock between these two calls):']
        for d, i0, j0, i1, j1 in jumps[:int(top)]:
            if d <= 0: break
            out.append('  %+9d  between #%d %s and #%d %s (cand #%d..#%d)' % (d, so_ + i0, sn[i0], so_ + i1, sn[i1], co_ + j0, co_ + j1))
            out.append('             stock ran meanwhile: %s' % others('stock', S[i0][2][0], S[i1][2][0]))
            out.append('             candidate ran meanwhile: %s' % others('candidate', C[j0][2][0], C[j1][2][0]))
        out.append('A jump right after a kernel call (wait / delay / send) means the task was descheduled longer: compare '
                   'that call\'s arguments (compare_call) and what ran instead.')
        return '\n'.join(out)[:6000]

    def t_sd_diff(self):
        """the SD-card command streams, stock vs candidate, over this case (the same logs as link_diff): commands
        by type both ways (reads / writes), the first command that differs or where the candidate stops, and the
        code issuing it in each build"""
        import io, contextlib, sddiff
        sl, cl, _ = self._link_logs()
        if not sl: return 'no candidate build yet'
        s, c = sddiff.load(sl), sddiff.load(cl)
        if not s and not c: return 'no SD commands logged (no card in this scenario, or an emulator without FRN_SD_LOG)'
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            sddiff.compare(s, c, sddiff.Names(self.case.get('cand_map')), ctx=4)
        return buf.getvalue()[:6000]

    def t_diff_summary(self, limit=24):
        """EVERY kind of difference between the builds over this case, one line each, in time order (stock main
        icount): the same call with a different small first argument (VALUE: a delay, an id, a mode -- strong
        evidence), commands on the companion link only one build sends, companion report counts, functions stock
        runs in a task that the candidate never runs anywhere, tasks whose call sequence diverges or stops,
        the first differing screen. The earliest is the most likely cause; later ones are usually consequences."""
        import linkdiff, collections
        items = []                                   # (stock icount or None, kind, text)
        S, C = self._seq('stock'), self._seq('candidate')
        def ic_at(ctx, idx):
            q = S.get(ctx) or []
            return q[min(idx, len(q) - 1)][2][0] if q else None
        # 1. the companion link
        try:
            sl, cl, same = self._link_logs()
            if sl:
                sp, cp = linkdiff.load_pairs(sl), linkdiff.load_pairs(cl)
                fmt = lambda m: '%02x [%s]' % (m[1], ' '.join('%02x' % b for b in m[2]))
                for kind, m, k, (lp, _) in linkdiff.command_divergences(sp, cp):
                    ic = (m[3] if kind == 'missing' else (lp[3] if lp else None)) or None
                    items.append((ic, 'LINK', ('the candidate NEVER SENDS command %s (stock\'s command #%d)' if kind == 'missing'
                                               else 'the candidate sends command %s that stock never sends (its #%d)')
                                  % (fmt(m), k) + ' -> link_lead'))
                rs, rc_ = (collections.Counter(x[1] for x in linkdiff.messages(p_, 'c')) for p_ in (sp, cp))
                miss = ['%s %d/%d' % (chr(k), rc_[k], rs[k]) for k in sorted(rs) if rc_[k] < rs[k] and rs[k] - rc_[k] > 1]
                if miss: items.append((None, 'LINK', 'the candidate receives fewer companion reports (type cand/stock): %s -> link_diff' % ', '.join(miss)))
        except Exception as e_:
            items.append((None, 'LINK', 'link comparison failed: %s' % e_))
        # 1b. the SD card
        try:
            import sddiff
            sl, cl, _ = self._link_logs()
            if sl:
                ss, cc = sddiff.load(sl), sddiff.load(cl)
                key = lambda e: (e[0], e[1]); n = min(len(ss), len(cc))
                k = next((i for i in range(n) if key(ss[i]) != key(cc[i])), n)
                if ss and not (k == len(ss) == len(cc)):
                    nm = sddiff.Names(self.case.get('cand_map'))
                    e = ss[k] if k < len(ss) else None
                    what = sddiff.fmt(e, nm, False) if e else '(stock issues nothing more)'
                    w_s = sum(1 for x in ss if x[0] in ('CMD24', 'CMD25')); w_c = sum(1 for x in cc if x[0] in ('CMD24', 'CMD25'))
                    items.append((e[4] if e and e[4] else None, 'SD CARD',
                                  ('the candidate STOPS using the card after command #%d' % k if k == len(cc) else
                                   'card command #%d differs' % k) +
                                  ' -- stock next: %s; card writes stock %d / candidate %d -> sd_diff' % (what, w_s, w_c)))
        except Exception as e_:
            items.append((None, 'SD CARD', 'sd comparison failed: %s' % e_))
        # 2. functions stock runs in a task that the candidate never runs at all (whole trace)
        cand_names = set()
        for q in C.values():
            for e in q:
                n = self._fn_name(e); cand_names.add(n)
                m_ = re.search(r'_([0-9a-f]{8})$', n)
                if m_: cand_names.add('0x' + m_.group(1).lstrip('0'))    # stock knows it only by address
        first = {}
        for ctx, q in S.items():
            if ctx.startswith(('irq', 'sp')): continue
            for i, e in enumerate(q):
                n = self._fn_name(e)
                if n not in cand_names and (n not in first or e[2][0] < first[n][0]):
                    first[n] = (e[2][0], ctx, i)
        by_ctx = collections.defaultdict(list)
        for n, (ic, ctx, i) in first.items(): by_ctx[ctx].append((ic, i, n))
        for ctx, lst in by_ctx.items():
            lst.sort(); ic, i, n = lst[0]
            items.append((ic, 'NEVER RUN', 'stock runs %s in %s (call #%d)%s; the candidate never calls it anywhere -> '
                          'calls stock %s %d / read_source %s' % (n, ctx, i, (' and %d more functions there the candidate never runs'
                          % (len(lst) - 1)) if len(lst) > 1 else '', ctx, max(0, i - 10), n)))
        # 3. task call sequences that diverge or stop short
        for l in summary_lines(self.case.get('diff') or ''):
            ma = re.match(r'^(\S+): first r4 ARG divergence at call #(\d+)(?: \(cand #\d+\))?:\s+S: (.*?)\s{2,}C: (.*)$', l)
            if ma and not ma.group(1).startswith(('irq', 'sp')):
                ctx, k = ma.group(1), int(ma.group(2))
                fa = lambda s_: (lambda m_: int(m_.group(1), 16) if m_ else None)(re.search(r'\((0x[0-9a-f]+)', s_))
                vs_, vc_ = fa(ma.group(3)), fa(ma.group(4))
                small = vs_ is not None and vc_ is not None and vs_ < 0x10000 and vc_ < 0x10000
                if not small:       # two different addresses: often allocation order, not a bug -- listed last
                    items.append((None, 'ADDRESS', '%s call #%d: first argument is a different address (stock %s, '
                                  'candidate %s) -- often only allocation order -> compare_call %s %d'
                                  % (ctx, k, ma.group(3).strip()[:60], ma.group(4).strip()[:60], ctx, k)))
                    continue
                items.append((ic_at(ctx, k), 'VALUE', '%s call #%d: same call, different first argument -- stock %s | '
                              'candidate %s -> compare_call %s %d' % (ctx, k, ma.group(3).strip()[:90],
                                                                        ma.group(4).strip()[:90], ctx, k)))
                continue
            m = re.match(r'^(\S+): stock (\d+) calls, cand (\d+) calls(?:, first divergence at call #(\d+))?', l)
            if not m: continue
            ctx, ns, nc, dv = m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)
            if ctx.startswith(('irq', 'sp')): continue
            if dv is not None:
                items.append((ic_at(ctx, int(dv)), 'TASK', '%s: call sequences diverge at call #%s (stock %d calls, candidate %d) -> diff_detail %s'
                              % (ctx, dv, ns, nc, ctx)))
            elif nc < ns:
                items.append((ic_at(ctx, nc), 'TASK', '%s: the candidate stops after %d of stock\'s %d calls -> calls candidate %s %d'
                              % (ctx, nc, ns, ctx, max(0, nc - 10))))
        # 4. the screen
        if self.case.get('screen'):
            try:
                import frames as FR
                sf = FR.load(self.case['stock'] + '.frames'); cf = FR.load(self.case['cand'] + '.frames')
                j = next((k for k in range(min(len(sf), len(cf))) if sf[k][2] != cf[k][2]), min(len(sf), len(cf)))
                items.append((sf[j][1] if j < len(sf) else None, 'SCREEN', 'screen %d differs (stock shows %d screens, candidate %d) -> who_drew'
                              % (j, len(sf), len(cf))))
            except Exception as e_:
                items.append((None, 'SCREEN', 'the screen differs (%s)' % e_))
        if not items: return 'no differences found between the builds over this case'
        timed = sorted((x for x in items if x[0] is not None), key=lambda x: x[0])
        untimed = sorted((x for x in items if x[0] is None), key=lambda x: x[1] == 'ADDRESS')
        rows = ['%2d. %-9s %s%s' % (k + 1, kind, ('[ic %d] ' % ic) if ic is not None else '', txt)
                for k, (ic, kind, txt) in enumerate(timed[:limit] + untimed)]
        if len(timed) > limit: rows.append('    (+%d later differences)' % (len(timed) - limit))
        return '\n'.join(rows)

    def t_link_lead(self):
        """the main->companion commands only one build sends, located in the traces: the context and call that
        was running when it was sent, and the functions one build ran (any context) between the last command
        both sent and that one which the other build ran fewer times -- the code that decided to send it"""
        import linkdiff, collections
        sl, cl, same_run = self._link_logs()
        if not sl: return 'no candidate build yet'
        dvs = linkdiff.command_divergences(linkdiff.load_pairs(sl), linkdiff.load_pairs(cl))
        if not dvs: return 'the main->companion command streams match (up to small reorderings)'
        fmt = lambda m: '%02x [%s]' % (m[1], ' '.join('%02x' % b for b in m[2]))
        out = []
        for kind, m, k, (sp, cp) in dvs:
            who, other = ('stock', 'candidate') if kind == 'missing' else ('candidate', 'stock')
            out.append('%s: %s #%d %s -- %s never sends it. Last command both sent before it: %s.'
                       % ('MISSING in the candidate' if kind == 'missing' else 'EXTRA in the candidate',
                          who, k, fmt(m), other, fmt(sp) if sp else '(none)'))
            if not same_run or not m[3] or not sp or not sp[3] or not cp[3]:
                out.append('  (no main icounts: logs are not from the case trace runs -- locate it with find_calls)')
                continue
            at = self._call_at_ic(who, m[3])
            if at: out.append('  %s sent it at main icount %d, inside %s call #%d (%s).' % (who, m[3], at[0], at[1], at[2]))
            mine, theirs = (sp, cp) if who == 'stock' else (cp, sp)
            span = m[3] - mine[3]
            wc, ww = self._calls_between(who, mine[3], m[3])
            oc, _ = self._calls_between(other, theirs[3], theirs[3] + span)
            # what decides to send a command runs in a TASK and is ABSENT on the other side; interrupt handlers and
            # polling loops differ only in counts (timing), so they go last
            is_task = lambda n: not ww[n][0].startswith(('irq', 'sp'))
            absent = [n for n in wc if not oc.get(n)]
            fewer = [n for n in wc if 0 < oc.get(n, 0) < wc[n]]
            order = lambda ns: sorted(ns, key=lambda n: (ww[n][0], ww[n][1]))
            rows = ([(n, 'never') for n in order(x for x in absent if is_task(x))] +
                    [(n, 'never') for n in order(x for x in absent if not is_task(x))])
            if rows:
                out.append('  Functions %s ran between the last common command and this one (main icount %d..%d) that '
                           '%s did NOT run at all in the same-length window after its own last common command, task '
                           'contexts first (name, first %s context #call):' % (who, mine[3], m[3], other, who))
                out += ['    %-48s %s #%d' % (n, ww[n][0], ww[n][1]) for n, _ in rows[:30]]
                if len(rows) > 30: out.append('    (+%d more)' % (len(rows) - 30))
                if fewer: out.append('  (%d more ran in both, only more often in %s -- timing, usually)' % (len(fewer), who))
            else:
                out.append('  %s ran nothing in that window that %s did not: the difference is in a value -- '
                           'compare_call the sending calls.' % (who, other))
        return '\n'.join(out)[:7000]

    def t_not_a_code_bug(self, kind='timing', evidence=''):
        """finish WITHOUT an edit: the difference is not the firmware's. Verified by machinery, not trusted:
        the judge re-runs STOCK with the companion MCU slightly faster and slower; the claim holds only if
        stock itself then differs from its own reference at or before this case's difference."""
        if kind != 'timing':
            return 'NOT ACCEPTED: the only verifiable kind is "timing" (stock differs from itself under companion-timing jitter)'
        if self.touched and self._has_net_diff():
            return ('NOT SUBMITTED: you have edits -- a "not a code bug" verdict carries none. revert_file them first '
                    '(or submit them as a fix instead).')
        self.submitted = dict(class_id='NOT-CODE', summary='not a code bug: %s' % kind, evidence=evidence, no_code=kind)
        return 'submitted as NOT A CODE BUG (%s); the judge will check it against stock under timing jitter' % kind

TOOLS_SPEC = [
    ('diff_detail', 'The divergence of one context with N lines of surrounding calls (stock S: vs candidate C:).',
     {'context': 'string', 'lines': 'integer'}, ['context']),
    ('calls', 'Calls of one context, in order, with r4..r7 (side = stock | candidate). #index uses the SAME numbering '
     'as diff_detail (max 60 per call). The two sides drift apart after a divergence: use align to pair them, not equal indexes.',
     {'side': 'string', 'context': 'string', 'start': 'integer', 'count': 'integer'}, ['side', 'context', 'start']),
    ('find_calls', 'Search a context\'s call sequence by function-name substring/regex (matches function NAME only, not '
     'argument values) and/or nearest icount. Combine pattern + around_icount to focus near a timestamp.',
     {'side': 'string', 'context': 'string', 'pattern': 'string', 'around_icount': 'integer', 'count': 'integer'},
     ['side', 'context']),
    ('align', 'Stock calls around stock_index paired with the candidate calls they correspond to (sequence alignment '
     'by function). Shows which call the candidate skipped, added or reordered.',
     {'context': 'string', 'stock_index': 'integer', 'count': 'integer'}, ['context', 'stock_index']),
    ('effects', 'Every load/store/call/return/reti of a context from call #call_index onward (side = stock | candidate; '
     'same numbering as diff_detail and calls); before=N also shows the N records that precede the call.',
     {'side': 'string', 'context': 'string', 'call_index': 'integer', 'max_records': 'integer', 'before': 'integer'},
     ['side', 'context', 'call_index']),
    ('compare_call', 'ONE call, both builds side by side: the function\'s own loads and stores in order (address = value), '
     'nested calls as one line; stack accesses hidden unless include_stack (frame layouts differ by compiler). '
     '"!=" marks values that differ: the first one is where the data diverged. Use it to '
     'ANSWER "which value differs" instead of reasoning about it.',
     {'context': 'string', 'stock_index': 'integer', 'include_stack': 'boolean'}, ['context', 'stock_index']),
    ('last_writer', 'The last stores to an address (hex string) before call #call_index of a context, on one side, '
     'with the value and the function that stored it: where a wrong value came from.',
     {'side': 'string', 'address': 'string', 'context': 'string', 'call_index': 'integer'},
     ['side', 'address', 'context', 'call_index']),
    ('call_site', 'The instructions that MADE call #stock_index of a context, stock and candidate side by side: how each '
     'build computes the arguments. Indirect calls (call @rX) show the function the trace saw them reach.',
     {'context': 'string', 'stock_index': 'integer', 'before': 'integer'}, ['context', 'stock_index']),
    ('rom_words', 'Data words of the stock or candidate firmware IMAGE at an address (vtables, tables, constants), '
     'code pointers named, each word also as two signed halfwords. Never stock_disasm data.',
     {'side': 'string', 'address': 'string', 'count': 'integer'}, ['side', 'address']),
    ('try_fix', 'Rebuild with your edits and re-run the case to the failing step; reports whether the lead divergence '
     'moved or vanished and whether the crash changed. NOT final: the session continues. ~3-5 minutes. Use it as soon '
     'as you can name the wrong statement -- trying is cheaper than another turn of reasoning.', {}, []),
    ('who_woke', 'For a task that STOPS early in the candidate (a hang, not a crash): what the other contexts did in '
     'stock while that task was blocked before stock call #stock_index -- the wake-ups (mailbox sends, event flags, '
     'semaphores, task starts) marked <<, and whether the candidate ran each of them. The bug is usually in the '
     'waker that did not run, not in the waiting task.',
     {'context': 'string', 'stock_index': 'integer'}, ['context', 'stock_index']),
    ('who_drew', 'For a SCREEN difference: who drew pixel (x, y) of screen N -- the last writes (CPU stores and '
     'hardware stores: DMA, image processor fills/blits) to the pixel\'s framebuffer bytes (overlay layer brightness, '
     'its alpha, background layer) before the screen was shown, in stock and candidate, with the function and call '
     'index that wrote each. The case text gives the screen and a differing pixel.',
     {'screen': 'integer', 'x': 'integer', 'y': 'integer'}, ['screen', 'x', 'y']),
    ('restore_rejected', 'Re-apply the edit an earlier attempt submitted (rejected by the judge). Only after YOU have checked, '
     'against the stock disassembly or trace, that it is more faithful to stock than the original -- an earlier '
     'attempt\'s notes saying so is not that check. Then start from it and fix what it broke.',
     {'attempt': 'string'}, ['attempt']),
    ('clobber_check', 'Callee-saved registers (r8-r11) across one call and everything nested in it: lists each call that '
     'returns with r8-r11 changed, deepest first -- the deepest is the function that clobbers them (no save, or a '
     'frame overrun over its saved copy). Use it when a value held in r8-r11 is garbage after a call.',
     {'context': 'string', 'call_index': 'integer', 'side': 'string'}, ['context', 'call_index']),
    ('arity_check', 'Which argument registers stock\'s function actually reads (measured in the stock run) vs the number '
     'of parameters its C prototype declares: finds dropped or extra arguments (B-3 / B-20).',
     {'function': 'string'}, ['function']),
    ('compare_args', 'The arguments of one aligned call FOLLOWED THROUGH POINTERS: every r4..r7 pointing into RAM in '
     'both builds is compared by the CONTENTS of the object it points to (RAM replayed from the traces, hardware '
     'writes included; nested pointers one level deep, code pointers by function). Equal objects at different '
     'addresses compare equal; the same pointer to different contents does not -- shows which field differs.',
     {'context': 'string', 'stock_index': 'integer', 'words': 'integer'}, ['context', 'stock_index']),
    ('note', 'Record a finding you have ESTABLISHED (a fact with its evidence, or a hypothesis you ruled out). '
     'Notes are never elided and are handed to the next attempt. Note each finding as you make it.',
     {'finding': 'string'}, ['finding']),
    ('read_source', 'The source of a function: its C file (header gives its stock address), or, for code that is not C '
     '(__trap_* syscall stubs, kernel pieces, crt0), its assembly in cpu/gen.', {'function': 'string'}, ['function']),
    ('stock_disasm', 'Stock (original) disassembly of a function name or 8-hex-digit address. `length` is in BYTES (not instructions); omit `length` when passing a function name to disassemble the whole function.', {'function_or_address': 'string', 'length': 'integer'}, ['function_or_address']),
    ('candidate_asm', 'What fcc generated for a function (freshly compiled asm if you edited the function or funcs.h, otherwise cpu/out/obj/<fn>.asm).', {'function': 'string'}, ['function']),
    ('find', 'grep -E over cpu/src/*.c, cpu/gen/*.asm and cpu/include/*.h (first 40 hits).', {'pattern': 'string'}, ['pattern']),
    ('prototype', 'funcs.h prototype, structs.h typedef, or globals.h declaration of a name.', {'name': 'string'}, ['name']),
    ('bestiary', 'BESTIARY.md sections mentioning a class id (e.g. B-22) or keyword.', {'query': 'string'}, ['query']),
    ('run_fixer', 'Run a class fixer tree-wide. apply=false is a dry run (shows what it would change). Fixers: ' + ', '.join(FIXERS),
     {'name': 'string', 'apply': 'boolean'}, ['name']),
    ('write_source', 'Replace the code of ONE function file (everything after the @k10d header comment: #includes + the function). Compiles it and reports.',
     {'function': 'string', 'code': 'string'}, ['function', 'code']),
    ('edit_source', 'Change ONE exact snippet of a function\'s source: `old` (copied from read_source; whitespace may '
     'differ) becomes `new`. The rest of the function stays as it is -- use this for a fix of a statement, a condition '
     'or an argument instead of rewriting the whole function with write_source. Compiles it and reports.',
     {'function': 'string', 'old': 'string', 'new': 'string'}, ['function', 'old', 'new']),
    ('revert_file', 'Restore one function\'s C file under cpu/src back to git HEAD (discarding your edits to it), '
     'remove it from touched, and clear the prior try_fix verdict.',
     {'function': 'string'}, ['function']),
    ('frame_struct', 'Pack a range of Ghidra frame locals (first_local..last_local; highest hex suffix = lowest '
     'address = first field) into ONE contiguous C struct in exact stock address order with preserved widths, '
     'explicit gap padding, and rewritten references. apply=false previews; apply=true writes and compiles it.',
     {'function': 'string', 'first_local': 'string', 'last_local': 'string', 'apply': 'boolean'},
     ['function', 'first_local', 'last_local']),
    ('set_prototype', 'Replace a function\'s prototype in cpu/include/funcs.h -- REQUIRED when your fix adds or '
     'changes parameters (otherwise E4147B "declaration is incompatible"). Callers are rebuilt automatically.',
     {'name': 'string', 'prototype': 'string'}, ['name', 'prototype']),
    ('check_compiled', 'Compile a function as it is now and line up its calls against the stock function\'s calls '
     '(seconds). Do this after every edit BEFORE try_fix: it shows whether your change made the compiled code do what '
     'stock does (a call added/removed/reordered). edit_source / write_source runs it automatically.',
     {'function': 'string'}, ['function']),
    ('compile', 'Compile one function file with fcc and report errors.', {'function': 'string'}, ['function']),
    ('uninit', 'gcc uninitialised-read check of one function file.', {'function': 'string'}, ['function']),
    ('keep_side_fix', 'Bank an edit that is RIGHT against stock but is not this case\'s blocker (its try_fix showed no '
     'improvement, so submit refuses it): it must be the only changed file, stock_evidence must quote the stock '
     'instructions with addresses, and the boot regression gate must pass. It is committed on its own; the case '
     'goes on.', {'function': 'string', 'summary': 'string', 'stock_evidence': 'string'},
     ['function', 'summary', 'stock_evidence']),
    ('link_diff', 'The main<->companion CPU link at MESSAGE level, stock vs the current candidate build, over this case: '
     'commands the main sends ([cmd][len][payload]) and reports the companion sends ([type 0x40-0x5A][len][payload]), '
     'counted per type both ways, then the streams around the first differing message. Use it FIRST when the case '
     'involves the camera body (shutter, metering, AF, capture, power): a command the candidate never sends, or a report '
     'it never gets, explains divergences that appear tasks later. Uses the case trace runs\' own link logs (free); '
     'otherwise two scenario runs (~5 min), cached per build.',
     {}, []),
    ('lag', 'WHERE A TASK FALLS BEHIND STOCK IN TIME: the matched calls of one context where the candidate\'s lag '
     'behind stock jumps most, and what ran in other contexts meanwhile. Use it when a task reaches a wait (or sends) '
     'later than in stock and the wake order downstream flips -- e.g. a delay with the wrong length.',
     {'context': 'string', 'upto': 'integer'}, ['context']),
    ('diff_summary', 'Every kind of difference between the builds over this case, one line each, in time order: link '
     'commands only one build sends, companion reports missing, functions stock runs that the candidate never runs, '
     'tasks that diverge or stop, the first differing screen -- each with the tool call that follows it up.', {}, []),
    ('sd_diff', 'The SD-card COMMAND streams, stock vs candidate, over this case: reads/writes by type, the first command '
     'that differs or where the candidate stops using the card, and the code issuing it in each build. Use it for any '
     'case about files, folders, images or the card.', {}, []),
    ('link_lead', 'The first main->companion command that differs, located in the traces: the context and call index that '
     'was running when each build sent it, and the functions stock ran (any context) between the last command both '
     'builds sent alike and that one which the candidate ran fewer times -- the code that decided to send it. Follow '
     'those with calls / compare_call / read_source.', {}, []),
    ('not_a_code_bug', 'Finish WITHOUT an edit when the difference is not the firmware\'s -- kind "timing": the '
     'divergence follows the companion MCU\'s timing (it talks to the main CPU in instruction time, and the candidate '
     'runs a different number of instructions). The judge VERIFIES it: stock is re-run with the companion slightly '
     'faster and slower, and the claim only holds if stock then differs from its own reference at or before this '
     'case\'s point. Refused otherwise (the difference is then the candidate\'s). Use it instead of inventing a fix '
     'for a difference you have shown is timing; never as a way out of a hard case.',
     {'kind': 'string', 'evidence': 'string'}, ['kind', 'evidence']),
    ('submit', 'Finish: the bug class (B-xx or new), what you changed, and the STOCK evidence (instructions / trace records). The driver rebuilds and judges.',
     {'class_id': 'string', 'summary': 'string', 'evidence': 'string'}, ['class_id', 'summary', 'evidence']),
]
# every tool call carries a required `finding`: the model writes no reply text in tool turns, only thinking
# (which is trimmed) and tool calls -- so the one-sentence conclusion rides on the call itself and is saved
# as a note by the harness (run 10: 14 turns, 0 replies, 0 FINDING lines, 0 notes)
FINDING_DESC = ('One sentence: what you know NOW (your current conclusion) and why this call. Saved as a note; '
                'never repeat one you already wrote.')
TOOLS = [{'type': 'function', 'function': {'name': n, 'description': d,
          'parameters': {'type': 'object',
                         'properties': dict({k: {'type': v} for k, v in p.items()},
                                            **({} if n == 'note' else {'finding': {'type': 'string', 'description': FINDING_DESC}})),
                         'required': r + ([] if n == 'note' else ['finding'])}}}
         for n, d, p, r in TOOLS_SPEC]

# ---------------------------------------------------------------- guidance
def guidance():
    with open(os.path.join(ROOT, 'DEBUGGING_METHODOLOGY.md'), errors='replace') as fh:
        meth = fh.read()
    sec = lambda n: (re.search(r'(?ms)^## %d\..*?(?=^## \d+\.|\Z)' % n, meth) or re.search('', '')).group(0)
    with open(os.path.join(ROOT, 'BESTIARY.md'), errors='replace') as fh:
        best = fh.read()
    index = best[best.find('## BUG CLASS INDEX'):]
    with open(os.path.join(ROOT, 'docs', 'FR_ARCHITECTURE.md'), errors='replace') as fh:
        fr = fh.read()
    return (
        "You are fixing the recompiled firmware of the Pentax K10D camera (Fujitsu FR CPU, big-endian, uITRON "
        "RTOS). Stock is the original factory ROM binary (FWDC162B.BIN) -- never compiled from cpu/src. Only the "
        "candidate is recompiled by fcc from the Ghidra-decompiled C in cpu/src, and it must behave like stock. "
        "The camera currently CRASHES or draws wrong on a key press that stock handles. Every fix you "
        "land moves the recompiled firmware one step closer to booting the real camera UI. The driver has traced "
        "both builds through the same key presses and hands you the earliest divergence (THE LEAD).\n\n"
        "HOW TO WORK -- act, do not deliberate:\n"
        "- THE GOAL IS PROGRESS, NOT SAFETY. NOTHING YOU TRY CAN DO HARM: everything is in git, the camera is an "
        "emulator, every build and run is disposable, try_fix only tells you what happened, and the judge reverts "
        "any edit that does not pass. A guess that breaks boot costs one "
        "try_fix (~4 min) and shows you exactly what broke. Never skip a fix because it 'might break boot' or "
        "because you are unsure of some details: write your best version and try_fix it -- that is how unknowns "
        "become known. Never submit with no edit.\n"
        "- To change part of a function use edit_source (old snippet -> new); you do not need to have seen or to "
        "retype the rest of it. If a read was cut short or elided, run read_source again -- it is cheap.\n"
        "- A SCREEN difference (the case says THE SCREEN DIFFERS): start from who_drew, not from call lists. The case "
        "already shows who_drew for one differing pixel; run it on a few more pixels of the differing area (a pixel "
        "that is text in stock and wrong in the candidate). The first build-specific writer -- a function or a value "
        "that differs between stock and candidate for the same pixel byte -- is the lead: compare_call / call_site / "
        "compare_args on THAT call. Call-sequence offsets between the builds are usually unrelated noise here.\n"
        "- Keep each turn's thinking short: a few paragraphs, not pages. Once you name the next tool call or edit, "
        "issue it immediately without re-debating. Never quote an instruction, offset, or call index from memory "
        "after a tool result was elided -- re-run the tool (cheap). Every tool call carries a `finding`: one "
        "sentence with what you know NOW. Findings are saved as notes and shown back to you; build on them, never "
        "re-derive one.\n"
        "- The moment you can name the C statement that produces the wrong value, CHANGE IT (edit_source / write_source) and run "
        "try_fix -- in the same turn or the next. try_fix rebuilds and re-runs the case in ~4 minutes and tells you "
        "whether the lead moved or vanished; it is NOT final. Do not re-verify the whole function first: try_fix IS "
        "the verification. A wrong try costs one try and teaches you something; another turn of reasoning costs as "
        "much and teaches nothing.\n"
        "- The loop is: edit (edit_source / write_source) -> read its compiled-call check (appended automatically; check_compiled "
        "any time, seconds) -> only when the compiled code now does what stock does at the spot you fixed, try_fix "
        "(minutes). A compiled check that still differs from stock where you meant to fix it means: edit again, do "
        "not relink.\n"
        "- Lead vanished or moved later, crash gone or moved: submit. No effect: undo or adjust and try again. "
        "Rejected attempts are ALWAYS reverted to clean HEAD; restore_rejected only patches files on disk (trace "
        "tools keep reading the original trace until you run try_fix). Never submit a broken/unchanged edit to "
        "'record progress' -- call note for that.\n"
        "- Trust the tools' annotations -- '(traced)' values and computed constants are facts from the run.\n"
        "- The FIRST tool on any divergence is compare_call on the function where the two builds part (the parent whose child calls differ): its first != rows are the decision inputs -- a different value (last_writer it), a different address (pointer scaling / offset), or a different returned r4 (uninitialised return, B-26). Do not trace bytes by hand before you have looked at it.\n"
        "- At most 6 turns of investigation before your first try_fix.\n\n"
        "SYSTEM OVERVIEW (do not re-derive these):\n"
        "- The candidate image IS the stock image (FWDC162B.BIN) with the recompiled code overlaid: recompiled code is "
        "linked at >= 0x10840000, the reset vector goes to the relinked crt0, and vtables and confirmed function-pointer "
        "tables are patched to point at candidate code. The stock code is still physically present; the candidate "
        "executes a little of it by design (~0.2-0.6% of calls, where a table or path still points there) -- a call to "
        "a stock address from candidate code is not by itself a bug. Tools map candidate addresses back to the same "
        "function names as stock.\n"
        "- Kernel: Fujitsu REALOS (uITRON). Kernel and other code fcc cannot compile is HARVESTED byte-faithfully into "
        "cpu/gen/*.asm: identical bytes, with only calls to known functions relocated (LDI:32 #_name) -- so a harvested "
        "unit behaves exactly like stock given the same inputs. Syscalls go through __trap_X stubs (int #0x40). "
        "IMPORTANT: a `_10xxxxxx` suffix on a function name is just a Ghidra disambiguation suffix on a NORMAL C file "
        "in cpu/src/ (~5400 C files have one) -- NOT harvested asm. Only files where read_source prints 'ASSEMBLY (not C)' "
        "live in cpu/gen/. Likewise, almost ALL function names (including kernel wrappers: insert_into_timeout_queue_10010c18 is the mailbox SEND, "
        "called by mbx_send_message; allocate_kernel_object_10010fe0 / terminate_task_by_id_100114c0 are a WAIT / SIGNAL pair on "
        "one kernel object, called back to back -- they neither allocate nor terminate a task) "
        "were auto-proposed by a small model and are frequently wrong -- judge every function by its code/trace, NEVER its name.\n"
        "- Memory: 0x10xxxxxx ROM (code, rodata, vtables -- data at stock addresses); 0x80000000+ SDRAM (heap, task "
        "stacks around 0x801xxxxx, objects); 0x6a00xxxx internal RAM with kernel structures (current task id at "
        "0x6a003758, TCB array at 0x6a001be8); low RAM 0x8xxx = kernel save areas.\n"
        + ("- " + hw_mode_note() + "\n" if hw_mode_note() else "")
        + "- Trace contexts: tN = RTOS task N, irqNN = interrupt handler NN. Records: CALL (r4-r7 on arrival), RET (r4), "
        "RETI, IRQ entry, INT (syscall), LD/ST. Call indexes count CALLs only. A task that blocks (waits on a mailbox, "
        "event flag, semaphore, sleep) simply has NO records until the dispatcher resumes it; the resume shows as a "
        "RETI into that task followed by RETs unwinding back to the waiting caller -- no CALL. So 'the candidate's t13 "
        "ends at call #250' usually means t13 blocked there and nobody woke it.\n\n"
        "HANGS (a step is not reached, nothing crashed): the lead is the task context whose calls END early. Its last "
        "call is where it waits. Use who_woke on the stock call where it resumes: it lists what other tasks did in "
        "stock meanwhile and marks the LIKELY WAKER (a send / set-flag that passes the value the task uses next). The "
        "waiting task is usually fine -- follow the waker's context in the candidate (diff_detail / align on it): "
        "its own first divergence is the real lead.\n\n"
        "DOMAIN PRIMER (do not re-derive these):\n"
        "- The K10D (a 2006 DSLR) has NO LIVE VIEW: the rear LCD shows only menus, info/status screens and image "
        "playback; the sensor is never shown on it. The screen is two 640x480 YCbCr 4:2:0 layers in SDRAM: layer A "
        "(background, opaque) and layer B (overlay) blended by B's 4-bit alpha plane. Before each redraw the firmware "
        "clears/fills or converts buffers with hardware engines (IMGP 0x4006xxxx, RESCON 0x400fxxxx, DMA -- all show "
        "as HWST in traces and may fire asynchronously while t0 idle runs, so check what armed the engine just before "
        "that icount), then the CPU draws text and icons. Each run is deterministic (a build repeats exactly), but stock and the candidate execute "
        "different instruction counts, so an asynchronous engine can finish at a different point in each build. Function names that say sensor / bayer / line buffer / live on that path are model-proposed MISNAMES -- "
        "judge a function by what it writes, not by its name.\n"
        "- In fcc (this compiler, these flags) plain `char` is UNSIGNED: a char load is LDUB alone (0..255); "
        "`signed char` is LDUB then EXTSB. Ghidra's `char` means SIGNED. So a Ghidra `char` compared with a negative "
        "constant (`cVar3 == -0x2c`), tested for sign (`cVar1 < '\\0'`), or a `short` compared with 0xffff, is WRONG "
        "as written: the comparison is never true (fcc warns W1514B 'pointless comparison of unsigned integer with a "
        "negative constant'). Write the byte's UNSIGNED value: `cVar3 == 0xd4` (0x100 - 0x2c), `(ushort)sVar1 != 0xffff` "
        "for a halfword -- that is what stock's code does (LDUB, then compare with #0xd4; no EXTSB). Use "
        "`signed char` only where the stock listing sign-extends the byte (EXTSB) before using it.\n"
        "- Virtual calls: `((vtbl_entry*)vt)[N].fn(((vtbl_entry*)vt)[N].adj + this, ...)` is a C++ virtual call "
        "with this-adjustment. vtbl_entry = { int16_t adj; (2 bytes pad); fn at +4 } = 8 bytes, so entry N is at "
        "vt+8N: adj = signed halfword at vt+8N, fn = word at vt+8N+4. The vtable pointer is usually at obj+0xc. "
        "Stock often precomputes &entry and adj+this into frame slots before the call. The decompiler's index N is "
        "correct; read vtables with rom_words, never with stock_disasm.\n"
        "- Ghidra names frame locals by their STOCK offset below the stack pointer at function ENTRY: auStack_30 "
        "lives 0x30 below it. r14 sits lower than the entry SP by what the prologue pushed before `enter` plus 4, "
        "so the r14 displacement is NOT the name -- the stock listings annotate every @(r14,d) with its frame name "
        "and the C local declared there ('no C local' = a slot stock uses for a precomputed value). fcc lays the C locals out on "
        "its own (smaller frame, short spills packed next to words), so any access that runs past a local's end -- "
        "`*(uint32_t *)((int)&uStack_2c + i)`, `(int)auStack_18 + 4` on a 4-byte array, a copy loop over 'adjacent' "
        "locals -- lands on a DIFFERENT neighbour than in stock and clobbers it.\n"
        "- ALL numbers in tool output are HEX (displacements, immediates, frame names, offsets, addresses) -- "
        "stock listings, fcc assembly and annotations alike. The C source is the only place with decimal "
        "literals; never mix the two without converting.\n"
        "- Every disassembly line ends with `=> <C reading>`, destination first (FR writes the destination LAST: "
        "`mov r11,r5` sets r5; `cmp rA,rB` compares rB with rA), conditional branches read through the last cmp, "
        "delay-slot lines marked as running BEFORE the call/branch above them. Read the => column; do not re-derive "
        "FR operand order.\n"
        "- FR: `@(r14,disp)` is a byte displacement from the frame pointer r14; `@(r13,rX)` addresses r13+rX. "
        "`ldi:8 #0xd8,rX; extsb rX` is -0x28 (the listings compute these for you). `call:d`/`bra:d`/`ret:d` run the "
        "next instruction (delay slot) before transferring. r8-r11 are callee-saved; r4-r7 are arguments; a value "
        "in r5-r7 beyond a callee's parameters is dead and may differ.\n"
        "- Code that is not C lives in cpu/gen/*.asm (read_source / find cover it). `__trap_X(...)` in the C is a "
        "syscall stub in cpu/gen/syscall_traps.asm: `ldi:32 #X,r12; int #0x40; ret` -- byte-identical to the trap stock "
        "has inline, plus a call and a ret around it. Arguments pass through in r4-r7 untouched; what the kernel saves "
        "on entry (return pc, sp, rp) differs between builds because of that extra call and the different code "
        "addresses -- that is expected. The trace treats calls into these stubs as transparent. A trap is only the "
        "bug if the ARGUMENTS reaching it differ (call_site on it shows them).\n"
        "- Ghidra idioms to recognize: (1) Inlined C++ constructors emit `p2 = p1; if ((p1 != 0) || (p2 = heap_alloc(...), p2 != 0))` -- "
        "because `||` short-circuits when `p1 != 0`, `p2 == p1` (ONE single block, not 2-3 allocations). "
        "(2) Ghidra silently deletes dead stores (like prologue zero-init `= {0}`) whenever it drops an unreachable block/loop -- "
        "always check stock_disasm from function entry when restoring dropped code. "
        "(3) Never invent fcc register-allocation or 'implicit K&R drops r5-r7' bugs: check delay slots and incoming live r4-r7 first.\n"
        "- Addresses near the current r14/r15 (e.g. 0x801f8xxx in t2) are stack: they differ between builds "
        "legitimately (frame sizes differ). 0x80xxxxxx otherwise is RAM data/heap; 0x10xxxxxx is ROM code/data; "
        "candidate code lives at >= 0x10840000 and maps back to the same function names.\n\n"
        "EXPERIMENTS -- the first try is the SMALLEST edit that tests your hypothesis, not a faithful rewrite:\n"
        "- Never rewrite or re-decode a whole function before your first try_fix. Change the one or two statements "
        "your hypothesis names, try_fix, and let the result tell you what is next.\n"
        "- Suspect a value is clobbered between where it is computed and where it is used (spill overwritten by a "
        "copy / overrun)? Compute it at the use instead: e.g. pass `*(short *)(vt + 8*N) + obj` straight into "
        "the call, or keep it in a local that nothing overruns. If the lead moves, the clobber hypothesis is "
        "confirmed; then make the frame layout right.\n"
        "- Suspect a copy loop over 'adjacent' locals writes where stock does not? Delete it or replace it with the "
        "word moves into one properly sized buffer, try_fix, and see.\n"
        "- Suspect a dropped argument? Pass it, try_fix.\n"
        "- Found 2-6 sibling callers with the exact same bug pattern (e.g. split stack struct)? If locating which one ran takes >2 calls, fix all matching siblings and try_fix.\n"
        "An experiment that changes the lead -- even to a new, later divergence -- is progress: submit it or build "
        "on it.\n\n"
        "PLAYBOOK -- symptom -> class -> fix:\n"
        "- A value reloaded from the candidate's frame differs from what was stored (a spill clobbered), or a copy "
        "loop / pointer walk runs off a named local -> FRAME-LAYOUT ALIAS (B-1 / B-17 / B-22). Fix: give the locals "
        "that the access spans the stock layout -- replace them with ONE local of the real size in stock order "
        "(e.g. an 8-byte copy into uStack_2c means `uint32_t buf[2]` at that spot, or one struct whose members sit "
        "at the stock offsets the names give), and write the copy as the plain word moves stock does. A copy whose "
        "destination is never read afterwards may simply be deleted. run_fixer fix_frame_struct covers functions "
        "that use stk_frame. For any split range of Stack_XX/local_XX locals, use frame_struct(function, first_local, "
        "last_local, apply=true) instead of hand-writing the struct. Ghidra names a frame local by its distance below ENTRY sp, so the HIGHEST hex suffix is "
        "the LOWEST address = the FIRST struct field (e.g. uStack_88 first, then pvStack_84, ..., down to uStack_24); "
        "field offset = first_suffix - this_suffix (0x88 - 0x30 = +0x58); keep each declared width exactly (never "
        "narrow a uint32_t to uint16_t on big-endian).\n"
        "- A callee reads a register the candidate never set (garbage r5..r7) -> DROPPED ARGUMENT (B-3 / B-20): add "
        "the parameter and pass what stock passes (run_fixer check_vcall_forward for vtable calls).\n"
        "- The candidate reads/writes a DIFFERENT ADDRESS than stock for the same field (e.g. +0xb vs +0x2c) -> "
        "POINTER SCALING (B-9): in C, `p + k` with p an `int *` / struct pointer moves k * sizeof(*p) bytes. A "
        "decompiled `*(char *)(param_2 + 0xb)` with `int *param_2` reads byte 0x2c. Use byte arithmetic "
        "`*(uint8_t *)((uint8_t *)param_2 + 0x2c)` (or the right field) so the C says the byte offset stock uses.\n"
        "- A load/store of the right address with the wrong width or sign-extension -> WIDTH (B-12 / B-21): fix the "
        "type of the global/field.\n"
        "- `field == -1` on an unsigned narrow field never true -> B-25 (run_fixer fix_unsigned_negative_compare).\n"
        "- A hardware register written twice where stock writes once -> B-23 (run_fixer fix_mmio_single_store).\n"
        "- A garbage call followed by an early return -> unrecovered jump table B-24: rewrite as the switch stock has.\n"
        "- Arguments that are POINTERS: the differs compare pointer values, not what they point to. compare_args follows them: equal objects at different addresses (allocation order) are equal, and the SAME pointer to DIFFERENT contents shows the differing field -- use it whenever a call gets an object pointer and behaves differently.\n"
        "- A value kept in r8-r11 is garbage after a call -> clobber_check names the call that changed it (or "
        "shows none did: then the value was already wrong when the function was entered -- follow its caller).\n"
        "- A callee works on an argument its caller never set, or a C prototype looks wrong -> arity_check "
        "(the registers stock's function really reads vs the parameters C declares).\n"
        "- A wild ret (rp=0 / pc below 0x10000000) -> a saved return address was overwritten: the same "
        "FRAME-LAYOUT ALIAS as above, in the function that stored it.\n\n"
        "TOOLS for the lead: call_site (both builds' instructions that made the call, with traced values), "
        "compare_call (both builds' memory traffic in one call, '!=' where values differ; names the caller), "
        "last_writer (who stored a value), rom_words (ROM data), align/calls/effects (the call sequence). Call "
        "indexes are the same in every tool.\n\n"
        "RULES: stock is the oracle -- quote the stock instructions or trace records in submit(evidence). Keep C89 "
        "(fcc dialect). Never add __frv_reg_unset placeholders. Never add new writable static or global variables "
        "(cpu/link.opt has no RAM DATA/BSS section: non-const statics/globals land in read-only flash ROM at "
        "0x10A4xxxx where every store is lost; use stack locals, stock SDRAM 0x80xxxxxx, or `static const`). "
        "Do not rename functions or touch unrelated code.\n\n"
        + sec(4) + '\n\n' + index + '\n\n==== FR ARCHITECTURE ====\n' + fr[:12000])

# ---------------------------------------------------------------- llm
LIVE = None
def live(s):
    """the live feed (cpu/out/harness/live.log): the model's reasoning and replies as they stream,
    its tool calls and their full results. `tail -f` it to watch a session."""
    global LIVE
    if LIVE is None: LIVE = open(os.path.join(WORK, 'live.log'), 'a', buffering=1)
    LIVE.write(s); LIVE.flush()

def llm(messages, turn=0):
    # no max_tokens: it counts thinking too, and a cap cuts the analysis off mid-way (the server's
    # --reasoning-budget bounds thinking; check_reasoning_budget() refuses a small one at startup)
    payload = json.dumps({'model': MODEL, 'messages': messages, 'tools': TOOLS,
                          # Qwen3.8 thinking-mode sampling (model card). Low temperature in thinking
                          # mode loops: at 0.3, five turns repeated one paragraph to the 32k budget.
                          'temperature': 1.0, 'top_p': 0.95, 'top_k': 20, 'min_p': 0.0,
                          'stream': True,
                          # Qwen3.8's Jinja template defaults reasoning_effort to 'xhigh', which
                          # prepends "validate key assumptions, consider plausible alternatives..."
                          # at line 1 of the system prompt. 'medium' removes that over-hedging
                          # prompt while keeping full thinking and the server's 32k budget intact.
                          'chat_template_kwargs': {'enable_thinking': True,
                                                   'reasoning_effort': 'medium'}}).encode()
    req = urllib.request.Request(LLM, data=payload, headers={'Content-Type': 'application/json'})
    content, reasoning, tool_acc, mode = [], [], {}, [None]
    live('\n\n========== turn %d  [%s] ==========\n' % (turn, datetime.datetime.now().strftime('%H:%M:%S')))
    def put(s, kind):
        if mode[0] != kind:
            live({'think': '\n--- thinking ---\n', 'say': '\n--- reply ---\n'}[kind]); mode[0] = kind
        live(s)
    got_done = False
    with urllib.request.urlopen(req, timeout=1800) as r:
        for raw in r:
            line = raw.decode('utf-8', 'ignore').strip()
            if not line.startswith('data:'): continue
            data = line[5:].strip()
            if data == '[DONE]':
                got_done = True
                break
            try:
                delta = json.loads(data)['choices'][0].get('delta', {})
            except Exception:
                continue
            if delta.get('reasoning_content'):
                reasoning.append(delta['reasoning_content']); put(delta['reasoning_content'], 'think')
            if delta.get('content'):
                content.append(delta['content']); put(delta['content'], 'say')
            for tc in delta.get('tool_calls') or []:
                acc = tool_acc.setdefault(tc.get('index', 0), {'id': '', 'type': 'function',
                                                                 'function': {'name': '', 'arguments': ''}})
                if tc.get('id'): acc['id'] = tc['id']
                fn = tc.get('function') or {}
                if fn.get('name'): acc['function']['name'] = fn['name']
                if fn.get('arguments'): acc['function']['arguments'] += fn['arguments']
    if not got_done:
        raise ConnectionError('truncated SSE stream (EOF before data: [DONE])')
    msg = {'role': 'assistant', 'content': ''.join(content)}
    if reasoning: msg['reasoning_content'] = ''.join(reasoning)
    if tool_acc: msg['tool_calls'] = [tool_acc[k] for k in sorted(tool_acc)]
    return msg

def case_text(case, s):
    """ONE lead. A divergence in a task context comes before the crash it leads to (the crash ends
    the trace), so the lead is the EARLIEST divergence in the crashing context -- or in the first
    diverging task context -- and the crash is shown as its downstream symptom, not a second lead."""
    if case.get('is_boot_gate'):
        parts = ['CASE: boot regression gate failed (%s).' % case['step_text']]
    else:
        parts = ['CASE: scenario step %d failed (%s).' % (case['step'], case['step_text'])]
    if hw_mode_note():
        parts.append('HARDWARE: ' + hw_mode_note())
    try:
        parts.append('WHAT DIFFERS, in time order (stock main icount). THE EARLIEST LINE IS THE MOST LIKELY CAUSE; later '
                     'lines are usually its consequences. Start at line 1 and work down only when it is explained:\n'
                     + s.t_diff_summary())
    except Exception as e_:
        log('diff_summary in case text failed: %s' % e_)
    link_lead = None
    if not case.get('is_boot_gate'):
        try:
            ld = s.t_link_diff()
            if '<--' in ld or '>>' in ld:
                link_lead = s.t_link_lead()
                parts.append('THE LEAD -- THE COMPANION LINK DIFFERS from stock: the main CPU sends the camera body '
                             'different commands. Everything the screen and the call-level diffs below show comes '
                             'after this and is likely its consequence, so start here: find why the candidate does '
                             'not send what stock sends at the first differing command. The functions stock ran just '
                             'before it that the candidate did not are the place to look (calls / compare_call / '
                             'read_source on them).\n' + link_lead + '\n\nMessage counts and streams (link_diff):\n' + ld[:3500])
        except Exception as e_:
            log('link lead in case text failed: %s' % e_)
    if case.get('screen'):
        parts.append(('SECONDARY (after the link lead above) -- the screen differs' if link_lead else 'THE LEAD') + ' -- THE SCREEN DIFFERS from stock (screens are compared in the order they are shown; this '
                     'is the first one that differs). A drawing bug changes PIXELS: the call sequences can match '
                     'exactly while the candidate draws wrong. who_drew on a differing pixel names the code that wrote '
                     'it in each build; follow that call (compare_call / call_site / compare_args) to the value that '
                     'differs.\n' + case['screen'][:6000])
        # who_drew on the first differing pixel, run here: on a graphical bug the writers are the lead, and the
        # model otherwise starts from call lists (run 14)
        m_ = re.search(r'who_drew\((\d+), (\d+), (\d+)\)', case['screen'])
        if m_ and not link_lead:
            try:
                parts.append('who_drew%s -- the writes behind that pixel in each build (run it on more pixels of the '
                             'area; the first writer or value that differs between the builds is the lead):\n%s'
                             % (str(tuple(int(g) for g in m_.groups())), s.t_who_drew(*m_.groups())[:5000]))
            except Exception as e_:
                log('who_drew in case text failed: %s' % e_)
    # The companion link, run here when it differs: a body/camera bug shows as link messages the candidate
    # sends differently or never, and the screen lead above is often only its downstream symptom (run 34
    # never called link_diff on its own).

    cr = case.get('crash')
    tasks = list(case['contexts'])
    crash_ctx, tail = (None, '')
    if cr:
        try:
            crash_ctx, tail = crash_tail(case['cand'])
        except Exception as e:
            log('crash tail failed: %s' % e)
        if crash_ctx in tasks: tasks.remove(crash_ctx); tasks.insert(0, crash_ctx)
    lead = None
    if tasks:
        ctx = tasks[0]; blk = context_block(case['diff'], ctx)
        pts = [(int(m.group(1)), what) for what, rx in
               (('the first r4 ARGUMENT divergence', r'first r4 ARG divergence at call #(\d+)'),
                ('the first CALL-SEQUENCE divergence', r'first divergence at call #(\d+)'))
               for m in [re.search(rx, blk)] if m]
        if pts:
            idx, what = min(pts); lead = (ctx, idx)
            parts.append(('CALL-LEVEL DIFFERENCE (secondary: the lead is above; this may be its consequence or unrelated) -- ' if (case.get('screen') or link_lead) else 'THE LEAD -- chase this: ') + '%s in context %s, at call #%d. It is the earliest point where '
                         'the candidate does something stock does not%s. Find why: which value differs, where '
                         'the candidate computes it, and what the stock code computes instead.\n%s'
                         % (what, ctx, idx,
                            '; the crash below happens LATER in this same context and is its symptom' if cr else '',
                            s.t_align(ctx, idx, 14)))
            later = [(i, w) for i, w in pts if i != idx]
            if later:
                parts.append('(Later in %s, %s at call #%d -- probably a consequence of the lead.)' % (ctx, later[0][1], later[0][0]))
            parts.append('Diff of %s:\n%s' % (ctx, blk[:2500]))
    if cr:
        addr = ('The candidate pc 0x%08x is in the CANDIDATE build of %s (candidate code is relocated: candidate '
                'code starts at 0x10840000, stock code is below it; same function name = same function).' % (cr['pc'], cr['pc_fn']))
        if cr['bare']:
            why = ('%s is a bare `ret` (an empty stub), so this ret is its own: it was entered with rp=0, i.e. '
                   'reached by a jump or tail call from a caller that restored a corrupted return address, or '
                   'called through a garbage pointer. The call/return tail below shows how control got there.' % cr['fn'])
        elif cr['kind'] == 'ret':
            why = ('A wild ret at the start of a function is the last instruction of the function laid out before '
                   'it (%s): its saved return address was overwritten -- a local buffer/record written past its end '
                   '(B-1, B-17, B-22).' % cr['culprit'])
        else:
            why = 'A call through a null/garbage pointer (B-6 / B-18 / B-20).'
        parts.append('%s THE CANDIDATE CRASHED (stock does not):\n%s\n%s\n%s' % (
            'SYMPTOM --' if lead else 'THE LEAD --', cr['text'], addr, why))
        if tail:
            parts.append('Last calls/returns of %s before the crash (candidate):\n%s' % (crash_ctx, tail))
        csrc = _format_crash_source(s, cr, max_chars=5000 if not lead else 3000)
        if csrc:
            parts.append(csrc)
        if not lead and cr['culprit']:
            parts.append('--- stock disassembly of %s ---\n%s' % (cr['culprit'], s.t_stock_disasm(cr['culprit'], 0x140)[:5000]))
    # hangs: a task whose candidate call list simply ENDS where stock continues (no crash) is blocked
    ends = []
    for l in summary_lines(case['diff']):
        m = re.match(r'^(t\d+): stock (\d+) calls, cand (\d+) calls, first divergence at call #(\d+)', l)
        if m and int(m.group(4)) == int(m.group(3)) < int(m.group(2)): ends.append((m.group(1), int(m.group(3))))
    if ends and not cr:
        try:
            cs = s._seq('candidate')
            ends.sort(key=lambda e: cs[e[0]][-1][2][0] if cs.get(e[0]) else 0)
        except Exception as e_:
            log('hang ordering failed: %s' % e_)
        parts.append('HANG SIGNATURE -- these task contexts END early in the candidate while stock continues (blocked, '
                     'never woken), in the order they stopped: %s. The one that stopped FIRST is most likely the root '
                     '(the rest wait on it). who_woke(context, <the index where it ends>) shows its stock waker; '
                     'follow the waker in the candidate.' % ', '.join('%s at call #%d' % e for e in ends))
    if len(tasks) > 1: parts.append('Other diverging task contexts: ' + ', '.join(tasks[1:]))
    parts.append('IRQ contexts (irqNN) differing early are timing jitter between builds: ignore them unless no '
                 'task context diverges. All summary lines:\n' + '\n'.join(summary_lines(case['diff'])))
    return '\n\n'.join(parts)

KEEP_TOOL_RESULTS = 8       # tool results sent in full; older ones are elided (the model can re-run a tool)
KEEP_THINKING = 1           # assistant turns whose thinking is passed back in full. Each turn's
                            # thinking changes form exactly once (full -> tail) as the NEXT turn is sent,
                            # so the history prefix stays stable for the server's prompt cache; 6 full
                            # turns of 30-150k chars each pushed the context to ~250k tokens (two crashes)
THINK_TAIL = 2500           # older turns keep this many chars of the END of their thinking

def collapse_repeats(r):
    """drop every sentence the thinking already said: a looping turn repeats one paragraph until the
    budget runs out, and passed back verbatim it teaches the next turn to keep looping"""
    out, seen, dropped = [], set(), 0
    for s in re.split(r'(?<=[.!?\n])\s+', r):
        k = re.sub(r'\W+', ' ', s).strip().lower()
        if len(k) > 25 and k in seen: dropped += 1; continue
        seen.add(k); out.append(s)
    t = ' '.join(out)
    return t + ('\n[%d repeated sentences removed: this turn\'s thinking looped]' % dropped if dropped > 3 else ''), dropped
TOOL_RESULT_CAP = 6000
# A read-only tool runs in this process (its caches stay warm) under a wall-clock and memory bound: an
# unbounded query once ran 5 hours at 34 GB with the model idle and nothing logged (user_update, d-12-11).
# A 10 s interval timer checks elapsed time and resident memory and raises inside the tool when either
# exceeds its bound; the model is told to narrow the request.
TOOL_TIMEOUT = int(os.environ.get('HARNESS_TOOL_TIMEOUT', '900'))
LAG_WINDOW = 20000          # t_lag aligns at most this many calls (quadratic matcher)
TOOL_MEM_GROWTH = int(os.environ.get('HARNESS_TOOL_MEM_GB', '12')) << 30

class ToolBound(BaseException):     # not Exception: library code's `except Exception` must not swallow the bound
    pass

def _rss():
    try: return int(open('/proc/self/statm').read().split()[1]) * os.sysconf('SC_PAGE_SIZE')
    except Exception: return 0

def bounded(fn, *a, **k):
    import signal
    t0, m0 = time.time(), _rss()
    def tick(_sig, _frm):
        if time.time() - t0 > TOOL_TIMEOUT:
            raise ToolBound('ran longer than %d s' % TOOL_TIMEOUT)
        if _rss() - m0 > TOOL_MEM_GROWTH:
            raise ToolBound('grew past %d GB of memory' % (TOOL_MEM_GROWTH >> 30))
    old = signal.signal(signal.SIGALRM, tick)
    signal.setitimer(signal.ITIMER_REAL, 10, 10)
    try:
        return fn(*a, **k)
    finally:
        signal.setitimer(signal.ITIMER_REAL, 0, 0)
        signal.signal(signal.SIGALRM, old)
WRITE_BY = 8                # turn at which a session that has written nothing is told to test its hypothesis
READ_ONLY = {'who_drew', 'diff_detail', 'calls', 'find_calls', 'align', 'effects', 'compare_call', 'last_writer', 'call_site', 'rom_words', 'who_woke', 'check_compiled', 'clobber_check', 'arity_check', 'compare_args', 'read_source', 'stock_disasm', 'candidate_asm',
             'find', 'prototype', 'bestiary', 'uninit'}     # repeat guard applies (their result cannot change)

def notes_text(state):
    n = state.get('notes') or []
    return ''.join('\n    * %s' % x.replace('\n', '\n      ') for x in n)

NOTES_CAP = 3500

def compact(msgs, notes=None):
    """what is SENT each turn: the system prompt, the case and every model message in full, the last
    KEEP_TOOL_RESULTS tool results in full, older tool results cut to their head. When notes exist,
    append a bounded ESTABLISHED NOTES block to the final message only so the earlier prefix stays
    unchanged for the server's KV prompt cache. The full history stays in the checkpoint and transcript."""
    tool_idx = [i for i, m in enumerate(msgs) if m.get('role') == 'tool']
    old = set(tool_idx[:-KEEP_TOOL_RESULTS])
    # the model's own thinking is passed back (the template renders every assistant turn's <think>):
    # the last KEEP_THINKING turns in full, older ones cut to their END, where the conclusions are
    asst = [i for i, m in enumerate(msgs) if m.get('role') == 'assistant' and m.get('reasoning_content')]
    old_think = set(asst[:-KEEP_THINKING])
    out = []
    for i, m in enumerate(msgs):
        m = {k: v for k, v in m.items() if k != 'sig'}       # harness bookkeeping, not for the server
        if i in old_think and len(m['reasoning_content']) > THINK_TAIL:
            r = m['reasoning_content']
            m = dict(m, reasoning_content='[... earlier reasoning of this turn elided (%d chars); its end:]\n%s'
                     % (len(r) - THINK_TAIL, r[-THINK_TAIL:]))
        if i in old:
            c = m.get('content') or ''
            m = dict(m, content=c[:400] + ('\n[... %d chars elided to save context; call the tool again if you need it]' % (len(c) - 400) if len(c) > 400 else ''))
        out.append(m)
    if notes and len(out) > 2 and out[-1].get('role') in ('tool', 'user'):
        kept = []; total = 0
        for n in reversed(notes):
            line = '  * ' + n.replace('\n', ' ')
            if kept and total + len(line) + 1 > NOTES_CAP:
                break
            kept.append(line); total += len(line) + 1
        kept.reverse()
        omitted = len(notes) - len(kept)
        hdr = '\n\n[ESTABLISHED NOTES (%d%s) -- already established this attempt; build on them, do not re-derive:]\n' % (
            len(notes), (', showing newest %d' % len(kept)) if omitted else '')
        out[-1] = dict(out[-1], content=(out[-1].get('content') or '') + hdr + '\n'.join(kept))
    return out

CKPT = None
def save(state):
    """checkpoint after every turn / phase: the harness can be killed and resumed (--resume)"""
    tmp = CKPT + '.tmp'
    json.dump(state, open(tmp, 'w'))
    os.replace(tmp, CKPT)

def agent(state, turns):
    """run (or continue) the model session held in state['msgs']"""
    case = state['case']; s = Session(case)
    s.touched = set(state.get('touched', []))
    s.changed_protos = set(state.get('changed_protos', []))
    s.last_try_info = state.get('last_try_info')
    if not state.get('msgs'):
        live('\n\n#################### CASE: scenario step %d (%s), attempt %d ####################\n'
             % (case['step'], case['step_text'], state['att']))
        state['msgs'] = [{'role': 'system', 'content': guidance()},
                         {'role': 'user', 'content': case_text(case, s) +
                          ('\n\nEARLIER ATTEMPTS on this case. They all FAILED, so their notes are HYPOTHESES, not '
                           'findings: a claim about what stock does is only true once you have checked it against '
                           'the stock trace or disassembly, and a patch the judge rejected is not a fix (whatever its '
                           'notes call it). Use them to skip dead ends they ruled out with evidence; do not inherit '
                           'their theory -- the WHAT DIFFERS list above is current, they may predate it. '
                           'A VERIFIED CORRECTION block, if present, is checked and overrides them:\n' + state['prior'] if state['prior'] else '') +
                          '\n\nYou have %d turns. Follow HOW TO WORK: short turns, FINDING/NEXT, smallest edit + try_fix early.' % turns}]
        state['turn'] = 0
    else:
        live('\n\n#################### RESUMED at turn %d ####################\n' % state['turn'])
        if state['msgs'] and state['msgs'][0].get('role') == 'system':
            state['msgs'][0]['content'] = guidance()      # harness improvements apply to a resumed session
    msgs = state['msgs']
    s.notes = list(state.get('notes', []))
    seen = state.setdefault('seen', {})          # tool call signature -> turn it was first made
    while state['turn'] < turns and not state.get('submitted'):
        turn = state['turn']; left = turns - turn
        if turn == WRITE_BY and not s.touched:
            msgs.append({'role': 'user', 'content': '%d turns used and nothing tried yet. Take your best hypothesis '
                         'NOW: edit_source / write_source the change it implies and run try_fix (not final, ~4 minutes). A wrong '
                         'try teaches you something; another turn of reading does not.' % turn})
        if left == 8:
            msgs.append({'role': 'user', 'content': '8 turns left. Stop investigating: make your best-supported fix '
                         '(run_fixer apply or edit_source / write_source), compile it, and call submit with the stock evidence.'})
        elif left == 2:
            blocked = s._try_fix_blocks_submit()
            if blocked:
                msgs.append({'role': 'user', 'content': 'Last turns: your current edit did not improve the lead (%s), '
                             'so submit will refuse it. Either revise the edit or call note with what you established '
                             'for the next attempt.' % blocked})
            else:
                msgs.append({'role': 'user', 'content': 'Last turns: call submit now if your edit improves the lead; '
                             'otherwise call note with what you established.'})
        # the guidance as the code says NOW: a hot reload resumes with the saved messages, and a guidance fix
        # made mid-session must reach the running model (unchanged text keeps the server's prompt cache)
        if msgs and msgs[0].get('role') == 'system':
            g_ = guidance()
            if msgs[0]['content'] != g_: msgs[0]['content'] = g_; log('  guidance updated in the running session')
        m = None
        while m is None:
            try:
                view = compact(msgs, s.notes)
                size = sum(len(json.dumps(x)) for x in view)
                log('  turn %d: sending %d messages, %d chars (~%dk tokens)' % (turn, len(view), size, size // 3500))
                live('\n[context: %d messages, %d chars, ~%dk tokens]' % (len(view), size, size // 3500))
                m = llm(view, turn)
            except Exception as e:      # the server is down / restarting: wait, do not burn a turn
                log('llm error (%s); waiting for the model server' % e)
                while True:
                    time.sleep(30)
                    try:
                        urllib.request.urlopen(LLM.replace('/v1/chat/completions', '/health'), timeout=5); break
                    except Exception:
                        pass
        looped = 0
        if m.get('reasoning_content'):
            m['reasoning_content'], looped = collapse_repeats(m['reasoning_content'])
            if looped > 3: log('  turn %d: thinking looped (%d repeated sentences removed)' % (turn, looped))
        msgs.append({k: m[k] for k in ('role', 'content', 'reasoning_content', 'tool_calls') if m.get(k) is not None})
        tcs = m.get('tool_calls') or []
        # FINDING lines become notes (they survive thinking-trim and are handed to the next attempt)
        found = re.findall(r'(?im)^\s*\**FINDING:?\**:?\s*(.+)$', m.get('content') or '')
        for f in found:
            if f.strip() and f.strip() not in s.notes: s.notes.append(f.strip())
        if not tcs:
            msgs.append({'role': 'user', 'content': 'Use the tools; call submit when you have a fix.'})
        for tc in tcs:
            name = tc['function']['name']; args = {}
            try:
                args = json.loads(tc['function'].get('arguments') or '{}')
                fnd = (args.pop('finding', None) if name != 'note' else None) or ''     # note's finding is its argument
                fnd = fnd.strip() if isinstance(fnd, str) else ''
                if fnd and fnd not in s.notes: s.notes.append(fnd)
                sig = name + json.dumps(args, sort_keys=True)
                prev = seen.get(sig)
                recent = [i for i, x in enumerate(msgs) if x.get('role') == 'tool'][-KEEP_TOOL_RESULTS:]
                if (prev is not None and name in READ_ONLY
                        and any(msgs[i].get('sig') == sig for i in recent)):
                    res = ('REPEAT: you already called %s(%s) at turn %d and its full result is still above. '
                           'Re-reading it will not change it: pass different arguments or act on it (note what it shows, or test a fix).'
                           % (name, json.dumps(args, sort_keys=True), prev))
                else:
                    seen.setdefault(sig, turn)
                    log('  tool start', name, json.dumps(args)[:160])     # a call that never returns is still visible
                    if name in READ_ONLY:
                        try:
                            res = bounded(getattr(s, 't_' + name), **args)
                        except ToolBound as e:
                            import gc; gc.collect()
                            res = ('TOOL STOPPED: %s(%s) %s. Ask for less: a narrower window (fewer records, a '
                                   'nearer call index, one task), or a different tool.' % (name, json.dumps(args), e))
                            sig = None
                    else:
                        res = getattr(s, 't_' + name)(**args)
                    if name in ('write_source', 'edit_source', 'revert_file', 'frame_struct', 'run_fixer', 'set_prototype', 'restore_rejected', 'try_fix'): seen.clear()     # sources/trace changed: reads may differ
            except Exception as e:
                res = 'tool error: %s' % e; sig = None
            log('  tool', name, json.dumps(args)[:160], '->', str(res)[:120].replace('\n', ' | '))
            live('\n--- tool %s %s ---\n%s\n' % (name, json.dumps(args)[:400], str(res)[:6000]))
            msgs.append({'role': 'tool', 'tool_call_id': tc.get('id', name), 'content': str(res)[:TOOL_RESULT_CAP], 'sig': sig})
        if not tcs and not found and not s.submitted:
            msgs.append({'role': 'user', 'content': 'Act with a tool call (each carries your current finding). If you '
                         'can name the wrong statement: edit_source / write_source + try_fix.'})
        if looped > 20:     # after the tool results: a user message must not split a call from its results
            msgs.append({'role': 'user', 'content': 'Your last thinking went round in a loop (the same sentences '
                         'repeated %d times). Stop re-deriving: note what you have established, then take the '
                         'next concrete step (a tool call that tests your hypothesis, or a fix).' % looped})
        state['turn'] = turn + 1; state['touched'] = sorted(s.touched); state['changed_protos'] = sorted(s.changed_protos); state['submitted'] = s.submitted
        state['notes'] = s.notes; state['last_try_info'] = s.last_try_info
        save(state)
        hot_reload()        # a turn boundary: tools done, checkpoint saved, no model call in flight
    if not state.get('submitted') and not state.get('handoff_done'):
        # out of turns: one more turn, only to hand the findings on (the next attempt starts from them)
        msgs.append({'role': 'user', 'content': 'Out of turns. Call note (one or more times) with everything you '
                     'established and everything you ruled out, with the evidence, so the next attempt does not '
                     'repeat your work. No other tool.'})
        try:
            # a server hiccup must not cost the handoff (run 23: one truncated stream and the attempt's summary
            # was gone): retry like the main loop does, a few times
            m = None
            for k_ in range(6):
                try:
                    m = llm(compact(msgs, s.notes), state['turn']); break
                except Exception as e:
                    log('handoff turn: llm error (%s); retrying in 30s' % e); time.sleep(30)
            if m is None: raise RuntimeError('model server unavailable for the handoff turn')
            msgs.append({k: m[k] for k in ('role', 'content', 'reasoning_content', 'tool_calls') if m.get(k) is not None})
            for tc in m.get('tool_calls') or []:
                if tc['function']['name'] == 'note':
                    try: s.t_note(**json.loads(tc['function'].get('arguments') or '{}'))
                    except Exception: pass
            if not (m.get('tool_calls')) and (m.get('content') or '').strip():
                s.notes.append(m['content'].strip()[:1500])
        except Exception as e:
            log('handoff turn failed: %s' % e)
        state['notes'] = s.notes; state['handoff_done'] = True; save(state)
    json.dump(msgs, open(os.path.join(WORK, 'session_%d.json' % int(time.time())), 'w'), indent=1)
    s.submitted = state.get('submitted')
    return s

def revert(paths):
    if paths:
        sh(['git', 'checkout', '--'] + sorted(paths))
        sh(['git', 'checkout', '--', 'cpu/include'])

def dirty_files():
    rc, out = sh(['git', 'status', '--porcelain', '--untracked-files=no', '--', 'cpu'])
    return set(l[3:] for l in out.splitlines() if l.strip())

def screen_check(steps, sc):
    """(first differing screen | None, its description, (screen, pixels) signature) of a scenario run vs stock"""
    import frames as FR
    sd, _ = stock_frames(steps)
    j, text = FR.describe(sd, sc['frames'])
    return j, text, screen_sig(sd, sc['frames'])

def _sig_missing(sig):
    """True when a screen signature denotes a missing/unavailable screen (pixels is None or legacy -1)."""
    return sig is not None and (sig[1] is None or sig[1] < 0)

def screen_sig(sd, cd):
    """(first differing screen, differing pixels | None) -- what judge and try_fix compare; None when equal.
    differing pixels is None when one side never showed screen j (hang/crash/missing) or pixels are unavailable."""
    import frames as FR
    S, C = FR.load(sd), FR.load(cd)
    j = FR.first_diff(S, C)
    if j is None: return None
    if j >= len(S) or j >= len(C): return (j, None)
    pa, pb = FR.rgb(sd, j), FR.rgb(cd, j)
    return (j, FR.regions(pa, pb)[1] if pa and pb else None)

def boot_gate_case(state, g):
    """Turn a failed boot regression gate() result into a fixable case (case 0 at startup,
    or the next case if a partial boot fix still leaves a boot failure)."""
    import shutil
    os.makedirs(WORK, exist_ok=True)
    ct = os.path.join(WORK, 'cand_case.etr')
    cm = ct + '.map'
    src_cand = g.get('cand')
    if src_cand and os.path.exists(src_cand) and os.path.abspath(src_cand) != os.path.abspath(ct):
        shutil.copyfile(src_cand, ct)
    src_map = g.get('cand_map')
    if src_map and os.path.exists(src_map) and os.path.abspath(src_map) != os.path.abspath(cm):
        shutil.copyfile(src_map, cm)
    out_txt = g.get('out', '')
    diff_txt = g.get('diff', '')
    case = dict(
        is_boot_gate=True,
        step=0,
        step_text='boot gate (%s)' % BOOT_INPUT,
        stock=g.get('stock') or stock_boot_path(),
        cand=ct if os.path.exists(ct) else (src_cand or ct),
        cand_map=cm if os.path.exists(cm) else (src_map or cm),
        script=[BOOT_INPUT],
        diff=diff_txt,
        run=dict(out=out_txt, badpc=g.get('badpc', False), settled=g.get('settled', False)),
        contexts=[l.split(':')[0] for l in summary_lines(diff_txt) if l.startswith('t')][:4],
        crash=crash_of(out_txt),
        gate=dict(settled=g.get('settled', False), badpc=g.get('badpc', False),
                  stock_share=g.get('stock_share', 0.0), identical=g.get('identical', 0),
                  diverging=list(g.get('diverging') or [])),
    )
    log('case %d: boot regression gate failed (settled=%s badpc=%s share=%.2f%% diverging=%d)' % (
        state['n'], case['gate']['settled'], case['gate']['badpc'], case['gate']['stock_share'],
        len(case['gate']['diverging'])))
    mem = case_memory_load(case)
    if mem: log('case memory: %d earlier run(s) of this case -- their findings start the prior' % mem.count('\n=== run'))
    state.update(case=case, sc=dict(reached=-1, fail_step=0, passed=False, screen=None),
                 before_sig='\n'.join(summary_lines(diff_txt)), prior=mem, att=0, msgs=None, turn=0,
                 touched=[], changed_protos=[], submitted=None, last_try_info=None, phase='session')
    save(state)
    return state

def new_case(state, steps):
    sc = run_scenario(steps, os.path.join(WORK, 'scenario'), frames=os.path.join(WORK, 'scenario_frames'))
    sj, stext, ssig = screen_check(steps, sc)
    if sc['passed'] and sj is None: return False
    k = sc['fail_step'] if sc['fail_step'] is not None else sc['reached'] + 1
    screen = None
    if sj is not None:
        sd, sic = stock_frames(steps)
        ks = screen_step(steps, sj, sd, sic)
        if sc['passed'] or ks <= k:
            k = ks; screen = sj
    log('case %d: scenario fails at step %d (%s)%s%s' % (state['n'], k, steps[k] if k < len(steps) else '?',
                                                        ' after a [BADPC]' if sc['badpc'] else '',
                                                        ' -- the SCREEN differs first (screen %d)' % screen if screen is not None else ''))
    case = case_for_step(steps, k, frames=screen is not None)
    case.update(step=k, step_text=steps[k] if k < len(steps) else '?')
    if screen is not None:
        import frames as FR
        j2, t2 = FR.describe(case['stock'] + '.frames', case['cand'] + '.frames')
        case['screen'] = t2 if j2 is not None else stext
        case['screen_sig'] = list(screen_sig(case['stock'] + '.frames', case['cand'] + '.frames') or ssig)
    case['contexts'] = [l.split(':')[0] for l in summary_lines(case['diff']) if l.startswith('t')][:4]
    case['crash'] = crash_of(sc['out']) or crash_of(case['run']['out'])
    mem = case_memory_load(case)
    if mem: log('case memory: %d earlier run(s) of this case -- their findings start the prior' % mem.count('\n=== run'))
    state.update(case=case, sc=dict(reached=sc['reached'], fail_step=sc['fail_step'], passed=sc['passed'],
                                    screen=list(ssig) if ssig else None),
                 before_sig='\n'.join(summary_lines(case['diff'])), prior=mem, att=0, msgs=None, turn=0,
                 touched=[], changed_protos=[], submitted=None, last_try_info=None, phase='session')
    save(state)
    return True

def verify_timing_claim(state, steps):
    """(confirmed, text): does STOCK differ from its own reference, under companion-timing jitter, at or
    before the case's difference? Screen cases compare screens, task cases the lead context's first divergence."""
    case = state['case']; r_txt = []
    if case.get('is_boot_gate'):
        g_ok, g = gate()
        return g_ok, 'boot gate with measured timing tolerance: %s' % ('passes' if g_ok else 'still fails: %s' % g['diverging'][:3])
    sig = case.get('screen_sig')
    if sig:
        import frames as FR
        sj = sig[0]; sd, _ = stock_frames(steps)
        for r in JITTER_RATIOS:
            d = os.path.join(WORK, 'jitter_frames_%d' % r)
            run_scenario(steps, os.path.join(WORK, 'jitter_%d' % r), image=STOCK_BIN,
                         extra_env={'FRN_COMPANION_RATIO': str(r)}, frames=d)
            j = FR.first_diff(FR.load(sd), FR.load(d))
            r_txt.append('stock at companion ratio %d: first differing screen %s' % (r, 'none' if j is None else j))
            if j is not None and j <= sj:
                return True, '; '.join(r_txt) + ' (case: screen %d) -- stock itself changes there' % sj
        return False, '; '.join(r_txt) + ' (case: screen %d) -- stock is stable there under timing jitter' % sj
    lead = (case.get('contexts') or [None])[0]
    kline = next((l for l in summary_lines(case['diff']) if lead and l.startswith(lead + ':')), '')
    kc = first_div_call(kline)
    if not lead or kc is None: return False, 'no lead context divergence to compare'
    for r in JITTER_RATIOS:
        jt = os.path.join(WORK, 'jitter_case_%d.etr' % r)
        run_scenario(case['script'], os.path.join(WORK, 'jitter_case_%d' % r), trace=jt, image=STOCK_BIN,
                     extra_env={'FRN_COMPANION_RATIO': str(r)})
        rc, diff = sh(['python3', os.path.join(HERE, 'etr.py'), 'diff', case['stock'], jt, '--ctx', '0'], timeout=3600)
        jl = next((l for l in diff.splitlines() if l.startswith(lead + ':') and 'identical' not in l), '')
        kj = first_div_call(jl)
        r_txt.append('stock at companion ratio %d: %s %s' % (r, lead, 'diverges from itself at call #%d' % kj if kj is not None else 'identical'))
        if kj is not None and kj <= kc:
            return True, '; '.join(r_txt) + ' (case: %s at call #%d) -- stock itself changes there' % (lead, kc)
    return False, '; '.join(r_txt) + ' (case: %s at call #%d) -- stock is stable there under timing jitter' % (lead, kc)

def trace_progress(state, steps, k):
    """'' or a description, when the rebuilt candidate's lead task (the case's first diverging context) now
    diverges later than in the case's original diff -- or matches stock -- and no task context regressed
    (contexts first reached only after stock's differing screen do not count as regressions). Lets a chain
    of bugs be fixed one link at a time while the screen stays unchanged until the last link."""
    c2 = case_for_step(steps, k, cand_trace=os.path.join(WORK, 'judge_case.etr'))
    orig_diff = state['case'].get('diff_orig') or state['case']['diff']
    worse, better, _, rows = _compare_task_diffs(orig_diff, c2['diff'])
    if state['case'].get('screen_sig'):
        newly = beyond_screen_frontier(state['case'], c2['diff'], worse)
        worse = [c for c in worse if c not in newly]
    lead = (state['case'].get('contexts') or [None])[0]
    if worse or lead not in better: return ''
    return '; '.join('%s: %s' % (ctx, v) for ctx, v, _, _ in rows if ctx in better)

def judge(state, steps, a):
    """rebuild + gate + scenario; accept (commit) or revert. Returns True when accepted."""
    s_sub = state['submitted']; touched = state['touched']; k = state['case']['step']; sc = state['sc']
    if s_sub.get('no_code'):
        confirmed, txt = verify_timing_claim(state, steps)
        log('  %s: not a code bug (%s) -- %s' % ('CONFIRMED' if confirmed else 'REFUSED', s_sub['no_code'], txt))
        if confirmed:
            sig = state['case'].get('screen_sig')
            if sig:     # set the screen aside, so the next case is the next real difference
                sk = [x for x in os.environ.get('FRN_SKIP_SCREENS', '').split(',') if x]
                os.environ['FRN_SKIP_SCREENS'] = ','.join(sk + [str(sig[0])])
            state['prior'] += '\n- attempt %d: NOT A CODE BUG (timing), verified: %s' % (state['att'], txt)
            case_memory_save(state)
            return True
        state['prior'] += ('\n- attempt %d: claimed "not a code bug (timing)" -- REFUSED by the stock jitter check: %s. '
                           'The difference is the candidate\'s; find the code.' % (state['att'], txt))
        return False
    ok, errs, tail = build()
    verdict = None
    if not ok: verdict = 'build failed: %s' % errs[:5]
    elif state['case'].get('is_boot_gate'):
        g_ok, g = gate()
        if not g_ok:
            orig_diff = state['case'].get('diff_orig') or state['case']['diff']
            orig_crash = state['case'].get('crash')
            new_crash = crash_of(g.get('out', ''))
            worse, better, _, diff_rows = _compare_task_diffs(orig_diff, g.get('diff', ''))
            orig_share = (state['case'].get('gate') or {}).get('stock_share', 0.0)
            if worse:
                details = '; '.join('%s (%s)' % (ctx, v) for ctx, v, _, _ in diff_rows if ctx in worse)
                verdict = 'boot gate task regression: %s' % details
            elif g.get('stock_share', 0.0) >= 1.0 and orig_share < 1.0:
                verdict = 'boot gate stock share regressed: %.2f%%' % g['stock_share']
            elif new_crash and not orig_crash:
                verdict = 'boot gate introduced crash: %s' % new_crash['text'].splitlines()[0]
            elif not ((orig_crash and not new_crash and not g.get('badpc'))
                      or (orig_crash and new_crash and new_crash['pc'] != orig_crash['pc'])
                      or better):
                verdict = 'boot regression gate still fails with no progress: settled %s, share %.2f%%, badpc %s, diverging %s' % (
                    g['settled'], g['stock_share'], g['badpc'], g['diverging'][:4])
    else:
        g_ok, g = gate()
        if not g_ok: verdict = 'boot regression gate failed: settled %s, share %.2f%%, badpc %s, diverging %s' % (g['settled'], g['stock_share'], g['badpc'], g['diverging'][:4])
        else:
            sc2 = run_scenario(steps, os.path.join(WORK, 'scenario'), frames=os.path.join(WORK, 'scenario_frames'))
            sig2 = screen_check(steps, sc2)[2]; sig = sc.get('screen')
            sig_m = _sig_missing(sig); sig2_m = _sig_missing(sig2)
            if sc2['reached'] < sc['reached']: verdict = 'scenario got worse: reached step %d, was %d' % (sc2['reached'], sc['reached'])
            elif sig and sig2 and sig2[0] == sig[0] and ((sig_m and sig2_m) or (not sig_m and not sig2_m and sig2[1] == sig[1])):
                verdict = ('no effect: candidate still never shows screen %d' % sig[0] if sig_m
                           else 'no effect: the screen differs exactly as before (screen %d, %d pixels)' % (sig[0], sig[1]))
                tp = trace_progress(state, steps, k)
                if tp:
                    log('  judge: screen unchanged, accepted on TRACE PROGRESS: %s' % tp)
                    verdict = None
            elif sig and sig2 and sig2_m and (sig2[0] < sig[0] or (sig2[0] == sig[0] and not sig_m)):
                if sig2[0] < sig[0]:
                    verdict = ('screens got worse: candidate never shows screen %d: it stopped drawing '
                               '(hang/crash; before, screen %d differed)' % (sig2[0], sig[0]))
                else:
                    verdict = ('screens got worse: candidate never shows screen %d: it stopped drawing '
                               '(hang/crash; before, screen %d differed in %d pixels)' % (sig2[0], sig[0], sig[1]))
            elif sig and sig2 and sig2[0] < sig[0]: verdict = 'screens got worse: screen %d now differs, was %d' % (sig2[0], sig[0])
            elif sig and not (sig2 and sig2[0] == sig[0] and not sig_m and not sig2_m and sig2[1] > sig[1]):
                # Screen improved (or all screens match): also require no task context regressed
                # (diverged earlier or newly) relative to the case's original diff.
                c2 = case_for_step(steps, k, cand_trace=os.path.join(WORK, 'judge_case.etr'))
                orig_diff = state['case'].get('diff_orig') or state['case']['diff']
                worse, _, _, diff_rows = _compare_task_diffs(orig_diff, c2['diff'])
                newly = beyond_screen_frontier(state['case'], c2['diff'], worse)
                if newly:
                    log('  judge: %s newly reached (diverge after stock showed screen %d) -- not regressions'
                        % (', '.join(sorted(newly)), state['case']['screen_sig'][0]))
                    worse = [c for c in worse if c not in newly]
                if worse:
                    details = '; '.join('%s (%s)' % (ctx, v) for ctx, v, _, _ in diff_rows if ctx in worse)
                    verdict = 'task context regression despite screen improvement: %s' % details
            elif sig: verdict = 'screens got worse: screen %d differs in %d pixels, was %d' % (sig2[0], sig2[1], sig[1])
            elif sc2['reached'] == sc['reached'] and not sc2['passed']:
                c2 = case_for_step(steps, k, cand_trace=os.path.join(WORK, 'judge_case.etr'))
                if '\n'.join(summary_lines(c2['diff'])) == state['before_sig']: verdict = 'no effect: the divergence is unchanged'
    if verdict:
        # keep the rejected edit: a rejected fix can still be MORE faithful than what it replaced (run 10:
        # the rewrite restored the missing reg_framework_send and 2 of 3 missing branches, then broke a boot
        # path) -- the next attempt can restore it and build on it instead of starting over
        patch = os.path.join(WORK, 'rejected_att%d.patch' % state['att'])
        rc, diff = sh(['git', 'diff', '--'] + sorted(touched) + ['cpu/include'])
        open(patch, 'w').write(diff)
        fid = []
        for f in sorted(x for x in touched if x.endswith('.c')):
            fn = os.path.basename(f)[:-2]
            r_ = subprocess.run(['python3', os.path.join(HERE, 'asmdiff.py'), fn], capture_output=True, text=True, cwd=ROOT, env=ENV)
            fid.append('    ' + ' '.join(r_.stdout.split())[:300])
        log('  REJECTED:', verdict); revert(touched)
        state['prior'] += '\n- attempt %d (%s: %s) rejected: %s%s\n  its edit is saved: restore_rejected(%d) re-applies it ' \
                          '(start from it if it was more faithful to stock than the original):\n%s\n  fidelity of its ' \
                          'edit vs stock (asmdiff):\n%s' % (
            state['att'], s_sub['class_id'], s_sub['summary'][:300], verdict,
            ('\n  its notes:' + notes_text(state)) if state.get('notes') else '', state['att'],
            '\n'.join('    ' + l for l in diff.splitlines()[:80]), '\n'.join(fid) or '    (no C file)')
        build()
        return False
    log('  ACCEPTED:', s_sub['class_id'], s_sub['summary'][:200])
    if a.commit and touched:
        msg = '%s\n\n%s\n\nStock evidence:\n%s\n\nFound by divergence_harness: scenario step %d (%s).' % (
            commit_subject(s_sub, touched), s_sub['summary'], s_sub['evidence'], k, state['case']['step_text'])
        sh(['git', 'add'] + sorted(touched) + ['cpu/include']); sh(['git', 'commit', '-q', '-m', msg])
    return True

MIN_REASONING_BUDGET = 32768     # 8192 cut the 27B off mid-analysis on 5 of 8 turns (run 3)

def check_reasoning_budget():
    """refuse to run against a server that truncates thinking: find the llama-server on the LLM port
    and read its --reasoning-budget (-1 / absent = unlimited)"""
    port = re.search(r':(\d+)/', LLM).group(1)
    for d in glob.glob('/proc/[0-9]*/cmdline'):
        try: argv = open(d, 'rb').read().split(b'\0')
        except OSError: continue
        argv = [x.decode('utf-8', 'replace') for x in argv if x]
        if not argv or 'llama-server' not in os.path.basename(argv[0]) or '--port' not in argv: continue
        if argv[argv.index('--port') + 1] != port: continue
        rb = int(argv[argv.index('--reasoning-budget') + 1]) if '--reasoning-budget' in argv else -1
        if 0 <= rb < MIN_REASONING_BUDGET:
            sys.exit('llama-server on :%s runs --reasoning-budget %d: it cuts the model off mid-analysis. '
                     'Restart it with >= %d (memorai/llm.py) before running the harness.' % (port, rb, MIN_REASONING_BUDGET))
        log('llama-server on :%s: reasoning budget %s' % (port, 'unlimited' if rb < 0 else rb))
        return
    log('WARNING: no local llama-server on :%s found; cannot check its reasoning budget' % port)

MAP_LIVE = os.path.join(ROOT, 'cpu', 'out', 'firmware.map')

def snapshot_map(trace):
    """a candidate trace is only readable with the link map of the build that produced it (candidate
    addresses -> function names): every rebuild moves functions. Keep a copy beside the trace."""
    import shutil
    shutil.copy(MAP_LIVE, trace + '.map')
    if os.path.exists(CAND_BIN): shutil.copy(CAND_BIN, trace + '.bin')     # the image the trace ran on (memreplay)
    return trace + '.map'

_MAPS = {}
def maps_for(mapf):
    """etr.Maps for a given candidate link map (cached per file + mtime)"""
    import etr
    mapf = mapf if mapf and os.path.exists(mapf) else MAP_LIVE
    k = (mapf, os.path.getmtime(mapf))
    if k not in _MAPS:
        old = etr.MAPF; etr.MAPF = mapf
        try: _MAPS[k] = etr.Maps()
        finally: etr.MAPF = old
    return _MAPS[k]

def etr_env(case):
    return dict(ENV, ETR_MAP=case.get('cand_map') or MAP_LIVE)

CASE_MEM = os.path.join(WORK, 'case_memory')

def case_key(case):
    """the same case across runs: the failing step plus the lead (first diverging task context + call)"""
    lead = re.search(r'first (?:r4 ARG )?divergence at call #(\d+)', context_block(case['diff'], (case.get('contexts') or ['?'])[0]))
    prefix = 'boot' if case.get('is_boot_gate') else str(case.get('step'))
    return '%s_%s_%s' % (prefix, (case.get('contexts') or ['?'])[0], lead.group(1) if lead else '?')

def case_memory_load(case):
    p = os.path.join(CASE_MEM, case_key(case) + '.txt')
    return open(p).read() if os.path.exists(p) else ''

def case_memory_save(state):
    """a run that gives up on a case keeps what it learned: the next run of the same case starts from it.
    Rejected patches are copied beside it (restore_rejected still finds them by attempt number)."""
    import shutil
    os.makedirs(CASE_MEM, exist_ok=True)
    key = case_key(state['case']); p = os.path.join(CASE_MEM, key + '.txt')
    run = '\n=== run %s ===%s' % (datetime.datetime.now().strftime('%Y-%m-%d %H:%M'), state.get('prior') or '')
    # this run's attempt numbers mean nothing to the next run: point at the saved copies by name
    run = re.sub(r'restore_rejected\((\d+)\)', lambda m: "restore_rejected('%s_rejected_att%s.patch')" % (key, m.group(1)), run)
    open(p, 'a').write(run)
    for f in glob.glob(os.path.join(WORK, 'rejected_att*.patch')):
        shutil.copy(f, os.path.join(CASE_MEM, key + '_' + os.path.basename(f)))
    log('case memory saved: %s' % p)

def commit_subject(sub, touched):
    """'<touched functions>: <class_id> <first meaningful clause of summary>' within 72 chars.
    Strips markdown backticks (keeping non-path text), drops path tokens, redundant touched
    function names, empty/address-only parentheticals, and empty leading location phrases;
    falls through to the next sentence if the first clause becomes empty."""
    fns = [os.path.basename(f)[:-2] for f in sorted(touched) if f.endswith('.c')]
    cls = (sub.get('class_id') or '?').strip()
    head = '%s: %s' % (', '.join(fns[:2]) or 'fix', cls)
    if len(head) > 72:
        head = '%s: %s' % (fns[0] if fns else 'fix', cls)
    if len(head) > 72:
        return head[:72].rstrip(' .,;:-/')
    summ = ' '.join((sub.get('summary') or '').replace('`', '').split())
    # Drop path tokens (cpu/src|include|gen/..., *.c, *.h)
    summ = re.sub(r'(?:cpu/(?:src|include|gen)/[\w/.-]+|\b[\w/.-]+\.[ch]\b)', ' ', summ)
    # Drop touched function names from the summary so they are not repeated after the head
    for f in sorted(fns, key=len, reverse=True):
        summ = re.sub(r'\b%s\b' % re.escape(f), ' ', summ)
    # Delete parenthesised groups left empty or holding only addresses/punctuation
    summ = re.sub(r'\(\s*(?:@?0x[0-9a-fA-F]+|[,;:@\s/.-])*\s*\)', ' ', summ)
    summ = re.sub(r'\s+', ' ', summ).strip()
    summ = re.sub(r'\s+([,.;:])', r'\1', summ)

    def clean_clause(c):
        c = c.strip()
        for _ in range(4):
            prev = c
            c = re.sub(r'^(?:In\s+(?:the\s+)?(?:file|function)\b\s*[,;:-]*\s*|In\s*(?:[,;:-]+\s*)+|In\s+(?=in\b))', '', c, flags=re.I)
            c = re.sub(r'^(?:Fixed|Fix|Fixes)\b[\s:,-]*', '', c, flags=re.I)
            c = c.strip(' .,;:-/')
            if c == prev:
                break
        return re.sub(r'\s+([,.;:])', r'\1', re.sub(r'\s+', ' ', c)).strip(' .,;:-/')

    first = ''
    for clause in re.split(r'(?<=[.;:])\s+', summ):
        cleaned = clean_clause(clause)
        if cleaned:
            first = cleaned
            break
    room = 72 - len(head) - 1
    if room < 12 or not first:
        out = (head + ' fix') if len(head) + 4 <= 72 else head
        return out.rstrip(' .,;:-/')
    if len(first) > room:
        cut = first[:room]
        if ' ' in cut:
            word_cut = cut.rsplit(' ', 1)[0].rstrip(' .,;:-/(')
            if len(word_cut) >= 8:
                cut = word_cut
        first = cut.rstrip(' .,;:-/(')
        if first.count('(') > first.count(')'):
            first = first[:first.rfind('(')].rstrip(' .,;:-/')
    if not first:
        out = (head + ' fix') if len(head) + 4 <= 72 else head
        return out.rstrip(' .,;:-/')
    return '%s %s' % (head, first)

def restore_case(state):
    """an attempt's edits are reverted: its tools must read the ORIGINAL candidate trace again, not its tries"""
    c = state.get('case') or {}
    if 'cand_orig' in c: c['cand'] = c.pop('cand_orig')
    if 'diff_orig' in c: c['diff'] = c.pop('diff_orig')
    if 'cand_map_orig' in c: c['cand_map'] = c.pop('cand_map_orig')

_FCC_DELAYED_RE = re.compile(r'^\s*(?:CALL|BRA|JMP|RET|B(?:EQ|NE|LT|GE|LE|GT|C|NC|LS|HI|N|P|V|NV))\w*:D(?:\s|$)', re.I)

def _annotate_fcc_delay_slots(lines):
    out = []; delay = False
    for l in lines:
        s = l.strip()
        if delay and s and not s.startswith(';') and not s.endswith(':'):
            l = l + '    ; [delay slot: runs BEFORE the call/branch above]'
            delay = False
        elif _FCC_DELAYED_RE.match(l):
            delay = True
        out.append(l)
    return out

def hexify(line):
    """ONE number base in everything the model reads: frdis prints frame displacements in decimal
    (@(r14,-24)) and fcc assembly is decimal throughout (@(FP,-2), LDI #16, ENTER #92), while addresses,
    frame names and ldi immediates are hex -- the model kept converting (and mis-converting). Decimal
    displacements and immediates become hex; hex stays."""
    h = lambda v: ('-0x%x' % -v) if v < 0 else ('0x%x' % v)
    line = re.sub(r'@\(\s*(r1[345]|FP|SP|R1[345])\s*,\s*(-?\d+)\s*\)', lambda m: '@(%s,%s)' % (m.group(1), h(int(m.group(2)))), line)
    line = re.sub(r'#(-?\d+)(?![\dxXa-fA-F])', lambda m: '#' + h(int(m.group(1))), line)
    return line

SELF = os.path.abspath(__file__)
SELF_MTIME = os.path.getmtime(SELF)

def hot_reload():
    """the harness script changed on disk (tool / guidance improvements): re-exec it with --resume at a turn
    boundary, so improvements land without killing a live session mid-turn (restarting by hand lost the
    model's in-flight turn twice -- once as it was about to write its fix)"""
    try:
        if os.path.getmtime(SELF) <= SELF_MTIME: return
        rc = subprocess.run([sys.executable, '-c', 'import ast,sys; ast.parse(open(sys.argv[1]).read())', SELF]).returncode
        if rc != 0:
            log('hot reload skipped: %s does not parse' % SELF); return
    except OSError:
        return
    argv = [a for a in sys.argv[1:] if a != '--resume']
    log('harness changed on disk: re-exec with --resume at this turn boundary')
    live('\n[harness updated -- reloading at turn boundary]\n')
    os.execv(sys.executable, [sys.executable, SELF, '--resume'] + argv)

def main():
    global CKPT, HW_MODE, STOCK_BOOT
    ap = argparse.ArgumentParser()
    ap.add_argument('--cases', type=int, default=3); ap.add_argument('--attempts', type=int, default=3)
    ap.add_argument('--turns', type=int, default=40); ap.add_argument('--commit', action='store_true')
    ap.add_argument('--resume', action='store_true', help='continue the checkpointed session (edits kept)')
    ap.add_argument('--scenario', default=os.path.join(HERE, 'scenarios', 'first_boot.txt'))
    ap.add_argument('--hw-mode', choices=sorted(HW_MODES), default=None,
                    help='hardware emulation mode (default: %s)' % HW_MODE)
    ap.add_argument('--skip-screens', default=None,
                    help='comma-separated screens whose content difference is set aside (FRN_SKIP_SCREENS), so the '
                         'next differing screen becomes the case -- for a screen the loop has failed on repeatedly')
    a = ap.parse_args()
    if a.skip_screens is not None:
        os.environ['FRN_SKIP_SCREENS'] = a.skip_screens    # frames.first_diff reads it: case choice, try_fix, judge
    if a.hw_mode is not None:
        HW_MODE = a.hw_mode
        ENV.clear(); ENV.update(_build_env())
        STOCK_BOOT = stock_boot_path()
    check_reasoning_budget()
    os.makedirs(WORK, exist_ok=True)
    CKPT = os.path.join(WORK, 'checkpoint.json')
    SCENARIO_ENV.update(scenario_env(a.scenario))
    if SCENARIO_ENV: log('scenario environment:', ' '.join('%s=%s' % kv for kv in sorted(SCENARIO_ENV.items())))
    steps = scenario_steps(a.scenario)
    ck = json.load(open(CKPT)) if os.path.exists(CKPT) else None
    dirty = dirty_files()
    if a.resume:
        if not ck: sys.exit('--resume: no checkpoint at %s' % CKPT)
        if not dirty <= set(ck.get('touched', [])) | {'cpu/include/funcs.h'}:
            sys.exit('--resume: cpu/ has changes the checkpoint does not account for: %s' % sorted(dirty))
        state = ck
        log('RESUMING case %d attempt %d, phase %s, turn %d' % (state['n'], state['att'], state['phase'], state.get('turn', 0)))
    else:
        if ck and dirty and dirty <= set(ck.get('touched', [])) | {'cpu/include/funcs.h'}:
            log('reverting the edits of an interrupted session (checkpoint): %s' % sorted(dirty))
            revert(ck.get('touched', [])); dirty = dirty_files()
        if dirty: sys.exit('cpu/ has uncommitted changes; commit or stash them first:\n' + '\n'.join(sorted(dirty)))
        ok, errs, _ = build()
        if not ok: sys.exit('build fails before the harness starts: %s' % errs[:5])
        g_ok, g = gate()
        state = dict(n=0, phase='new_case')
        if not g_ok:
            boot_gate_case(state, g)
    while state['n'] < a.cases:
        if state['phase'] == 'new_case':
            if (state.get('case') or {}).get('is_boot_gate'):
                g_ok, g = gate()
                if not g_ok:
                    boot_gate_case(state, g)
            if state['phase'] == 'new_case' and not new_case(state, steps):
                log('scenario PASSES:', a.scenario)
                if os.path.exists(CKPT): os.remove(CKPT)
                return
        if state['phase'] == 'session':
            s = agent(state, a.turns)
            if not s.submitted:
                # keep its unfinished edit like a rejected one: the next attempt can re-apply it and finish it
                # instead of re-deriving it from the notes
                kept = ''
                if state['touched']:
                    rc, diff = sh(['git', 'diff', '--'] + sorted(state['touched']) + ['cpu/include'])
                    if diff.strip():
                        open(os.path.join(WORK, 'rejected_att%d.patch' % state['att']), 'w').write(diff)
                        gs = []
                        for f in sorted(x for x in state['touched'] if x.endswith('.c')):
                            rc_, head = sh(['git', 'show', 'HEAD:' + f])
                            if rc_ == 0 and os.path.exists(os.path.join(ROOT, f)):
                                g_ = added_guards(f, head, open(os.path.join(ROOT, f), encoding='latin-1').read())
                                if g_: gs.append(g_)
                        if gs:
                            kept = ('\n  its unfinished edit added a guard stock does not have (%s): it only hides the '
                                    'symptom, do NOT restore it -- the bad value it guards against is the lead.' % '; '.join(gs))
                        else:
                            kept = ('\n  its unfinished edit is saved: restore_rejected(%d) re-applies it:\n%s' % (
                                state['att'], '\n'.join('    ' + l for l in diff.splitlines()[:80])))
                revert(state['touched'])
                state['prior'] += '\n- attempt %d: ran out of turns without a fix.%s%s' % (
                    state['att'], (' Its notes (UNVERIFIED -- the attempt failed):' + notes_text(state)) if state.get('notes') else ' It left no notes.',
                    kept)
                restore_case(state)
                state.update(att=state['att'] + 1, msgs=None, turn=0, touched=[], changed_protos=[], submitted=None,
                             notes=[], seen={}, handoff_done=False, last_try_info=None)
            else:
                state['phase'] = 'judging'
            save(state)
        if state['phase'] == 'judging':
            if judge(state, steps, a):
                state.update(n=state['n'] + 1, phase='new_case'); save(state); continue
            restore_case(state)
            state.update(att=state['att'] + 1, msgs=None, turn=0, touched=[], changed_protos=[], submitted=None, phase='session',
                         notes=[], seen={}, handoff_done=False, last_try_info=None)
            save(state)
        if state['phase'] == 'session' and state['att'] >= a.attempts:
            log('case %d: no accepted fix after %d attempts' % (state['n'], a.attempts))
            case_memory_save(state)
            os.remove(CKPT); return
    if os.path.exists(CKPT): os.remove(CKPT)

if __name__ == '__main__':
    main()
