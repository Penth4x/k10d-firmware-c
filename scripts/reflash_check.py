#!/usr/bin/env python3
"""reflash_check.py -- the user firmware update (MENU held at power-on) as a candidate test.

Runs the update scenario as a SELF-update on each side: stock 1.31 updates with its own file, the candidate
with its own image (its first 0x840000 bytes as FWDC162B.BIN). Updating a camera with the firmware it already
runs is a no-op for the flasher (it skips identical sectors) on both, so the comparison covers the candidate's
whole update path; updating the candidate to STOCK would rewrite the sectors where they differ and show
progress screens stock's no-op update never draws. Requires of the candidate what stock does:
  1. screens: the same screens, screen for screen (prompt, YES, PHASE 1/2, PHASE 2/2, COMPLETE);
  2. card:    the card image is unchanged afterwards (the update only reads the card);
  3. flash:   the flash it leaves equals ITS update file outside the regions the updater keeps
              (per-unit sectors, boot block).
The stock run is cached by its card and the qemu binary, like first_boot's reference.

Usage: reflash_check.py [CANDIDATE.BIN]      (default cpu/out/candidate_FWDC162B.BIN)
Env: REFLASH_QEMU (default HARNESS_QEMU or the qemu-frn build), REFLASH_WORK (scratch directory).
Exit status 0 only if all three hold.
"""
import hashlib, os, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frames as FR
import reflash_ladder as LAD

STOCK = os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN')
QEMU = os.environ.get('REFLASH_QEMU', os.environ.get('HARNESS_QEMU', '/home/memorai/qemu-frn/build/qemu-system-frn'))
WORK = os.environ.get('REFLASH_WORK', os.path.join(ROOT, 'cpu', 'out', 'reflash_check'))
# UP selects YES once the prompt is up, OK starts
# done = the SD access LED (0x5000010E bit 0) turns on: the flasher blinks it forever after COMPLETE
SCRIPT = 'insns=60000000~70000000:key=up;insns=20000000~30000000:key=ret;led=1~3000000000:exit'


def run(image, card, d):
    """the update scenario on image with a private copy of card; returns (screens, card_after, saved)"""
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    mycard, saved, frames = (os.path.join(d, x) for x in ('card.img', 'saved.bin', 'frames'))
    shutil.copyfile(card, mycard)
    env = dict(os.environ, FRN_CARD_SLOT='0', FRN_BOOT_MENU='1', FRN_STRAP_BITS='', FRN_SD=mycard,
               FRN_FLASH_SAVE=saved, FRN_FRAMES=frames)
    with open(os.path.join(d, 'run.out'), 'w') as out:
        subprocess.run([sys.executable, os.path.join(HERE, 'input_run.py'), image, os.path.join(d, 'run'),
                        SCRIPT, '--timeout', '2700', '--qemu', QEMU], env=env, stdout=out,
                       stderr=subprocess.STDOUT)
    shots = FR.load(frames) if os.path.isdir(frames) else []
    return shots, open(mycard, 'rb').read(), open(saved, 'rb').read() if os.path.exists(saved) else None


def digest(*paths):
    h = hashlib.sha1()
    for p in paths:
        h.update(open(p, 'rb').read())
    return h.hexdigest()[:12]


def main():
    cand = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'cpu', 'out', 'candidate_FWDC162B.BIN'))
    os.makedirs(WORK, exist_ok=True)
    def make_card(path, update_file):
        subprocess.run([sys.executable, os.path.join(HERE, 'make_fat_card.py'), '--mbr', path, '32',
                        '%s=FWDC162B.BIN' % update_file], check=True, stdout=subprocess.DEVNULL)
    card = os.path.join(WORK, 'card.img')                    # stock's self-update: stock's own file
    if not os.path.exists(card):
        make_card(card, STOCK)
    stock_len = os.path.getsize(STOCK)
    cand_file = os.path.join(WORK, 'candidate_update.bin')   # the candidate's self-update: its own image,
    with open(cand, 'rb') as f, open(cand_file, 'wb') as g:  # cut to the update file's size (main + companion)
        g.write(f.read(stock_len))
    c_card_in = os.path.join(WORK, 'candidate_card.img')
    make_card(c_card_in, cand_file)
    card_bytes = open(c_card_in, 'rb').read()
    want = open(cand_file, 'rb').read()

    ref = os.path.join(WORK, 'stock_' + digest(card, QEMU, STOCK))
    if not os.path.exists(os.path.join(ref, 'done')):
        s_shots, _, _ = run(STOCK, card, ref)
        open(os.path.join(ref, 'done'), 'w').close()
    s_shots = FR.load(os.path.join(ref, 'frames'))

    c_shots, c_card, c_saved = run(cand, c_card_in, os.path.join(WORK, 'candidate'))
    ok = True
    same = sum(x[2] == y[2] for x, y in zip(s_shots, c_shots))
    good = same == len(s_shots) == len(c_shots)
    first = next((i for i, (x, y) in enumerate(zip(s_shots, c_shots)) if x[2] != y[2]), min(len(s_shots), len(c_shots)))
    print('screens: %s  candidate %d, stock %d, identical %d%s' % (
        'OK  ' if good else 'FAIL', len(c_shots), len(s_shots), same, '' if good else ', first difference at screen %d' % first))
    ok &= good
    changed = [i for i in range(len(card_bytes)) if c_card[i] != card_bytes[i]] if c_card != card_bytes else []
    print('card:    %s  %s' % ('OK  ' if not changed else 'FAIL', 'unchanged' if not changed else
                                   '%d bytes written, sectors %s' % (len(changed), sorted({i // 512 for i in changed})[:8])))
    ok &= not changed
    if c_saved is None:
        print('flash:   FAIL  nothing written')
        ok = False
    else:
        diff, moved = LAD.compare(c_saved, want, open(cand, 'rb').read()[:len(want)])
        good = not diff and not moved
        print('flash:   %s  %s' % ('OK  ' if good else 'FAIL', 'equals its own update file outside the kept regions' if good else
                                    '%d bytes differ from the update file, %d kept bytes changed' % (len(diff), len(moved))))
        ok &= good
    print('RESULT: %s' % ('PASS' if ok else 'FAIL'))
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
