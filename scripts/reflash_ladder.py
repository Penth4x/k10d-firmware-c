#!/usr/bin/env python3
"""reflash_ladder.py -- the user firmware update (MENU held at power-on), release after release.

Boots the first image, then for each next image: puts it on a FAT card as FWDC162B.BIN, powers on
with MENU held, answers the prompt (UP = YES, OK), lets the update run, and requires the flash the
emulator saves to equal the new image byte for byte (main 8 MiB + companion 256 KiB) outside the
per-unit sectors and the boot block, which the updater does not write and which must keep the old
camera's contents (docs/recovery.md: 0x6000 and 0x7E0000; 1.10 ships zeros at 0x60D4 that later
releases leave blank; the boot block differs between 1.11 and 1.20). The saved
image is the next rung's boot image, so each update also starts from a camera the previous one
produced. After each update the saved flash is also booted normally (no MENU, no card) and its
screens must equal a normal boot of the release image itself.

Usage: reflash_ladder.py WORKDIR IMAGE IMAGE [IMAGE ...]   (oldest first; each a FWDC162B.BIN)
Env: LADDER_QEMU (default qemu-frn build), LADDER_EXIT (main instructions per rung, default 2.5G).
Exit status 0 only if every rung matched.
"""
import os, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import frames as FR

QEMU = os.environ.get('LADDER_QEMU', '/home/memorai/qemu-frn/build/qemu-system-frn')
EXIT = int(os.environ.get('LADDER_EXIT', '2500000000'))
BOOT_INSNS = int(os.environ.get('LADDER_BOOT', '100000000'))
# YES is selected with UP once the prompt is up, OK starts the update
# done = the SD access LED (0x5000010E bit 0) turns on: the flasher blinks it forever after COMPLETE, as
# reflash_check.py uses; LADDER_EXIT is only the cap. Exiting at once saves the flash cleanly instead of
# running on to a fixed count and risking the wall-clock kill (-9 loses FRN_FLASH_SAVE).
SCRIPT = 'insns=60000000~70000000:key=up;insns=20000000~30000000:key=ret;led=1~%d:exit' % EXIT


def version(img):
    with open(img, 'rb') as f:
        h = f.read(0x20)
    v = int.from_bytes(h[0x1c:0x1e], 'big')
    return '%d.%02d' % (v // 0x100, v % 0x100)


# flash offsets [start, end) the user update never writes: the per-unit sectors, and the boot block
# (the raw-SD recovery loader; 1.20 changed it, a 1.11 camera updated to 1.20 keeps the 1.11 one)
PER_UNIT = ((0x6000, 0x8000), (0x7E0000, 0x7F0000), (0xF0000, 0x100000))


def compare(got, want, before):
    """byte differences from the release outside the per-unit sectors, and changes inside them"""
    keep = bytearray(len(want))
    for a, b in PER_UNIT:
        keep[a:b] = b'\x01' * (b - a)
    diff = [i for i in range(min(len(got), len(want))) if got[i] != want[i] and not keep[i]]
    moved = [i for a, b in PER_UNIT for i in range(a, b) if got[i] != before[i]]
    return diff, moved


def rung(work, n, boot, target):
    d = os.path.join(work, 'rung%d' % n)
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    card, saved, frames = (os.path.join(d, x) for x in ('card.img', 'saved.bin', 'frames'))
    # a partitioned card, as from a PC or new: 1.10 reads only those (1.20+ also read superfloppy cards)
    subprocess.run([sys.executable, os.path.join(HERE, 'make_fat_card.py'), '--mbr', card, '32',
                    '%s=FWDC162B.BIN' % target], check=True, stdout=subprocess.DEVNULL)
    env = dict(os.environ, FRN_BOOT_MENU='1', FRN_STRAP_BITS='', FRN_SD=card,
               FRN_FLASH_SAVE=saved, FRN_FRAMES=frames)
    with open(os.path.join(d, 'run.out'), 'w') as out:
        subprocess.run([sys.executable, os.path.join(HERE, 'input_run.py'), boot, os.path.join(d, 'run'),
                        SCRIPT, '--timeout', os.environ.get('LADDER_TIMEOUT', '3000'), '--qemu', QEMU], env=env, stdout=out,
                       stderr=subprocess.STDOUT)
    shots = FR.load(frames) if os.path.isdir(frames) else []
    if not os.path.exists(saved):
        return False, 'no flash saved (nothing was written); %d screens' % len(shots), d
    want, got, before = (open(p, 'rb').read() for p in (target, saved, boot))
    diff, moved = compare(got, want, before)
    if not diff and not moved and len(got) == len(want):
        return True, 'saved flash == target outside the per-unit sectors, which are kept (%d screens)' % len(shots), d
    return False, '%d bytes differ from the release, first 0x%x last 0x%x; %d per-unit bytes changed; %d screens' % (
        len(diff), diff[0] if diff else -1, diff[-1] if diff else -1, len(moved), len(shots)), d


def normal_boot(d, img, tag):
    """boot img with no keys held and no card for BOOT_INSNS main instructions; returns its screens"""
    frames = os.path.join(d, 'boot_%s.frames' % tag)
    shutil.rmtree(frames, ignore_errors=True)
    env = dict(os.environ, FRN_FRAMES=frames)
    for k in ('FRN_BOOT_MENU', 'FRN_SD', 'FRN_FLASH_SAVE', 'FRN_STRAP_BITS'):
        env.pop(k, None)
    with open(os.path.join(d, 'boot_%s.out' % tag), 'w') as out:
        subprocess.run([sys.executable, os.path.join(HERE, 'input_run.py'), img, os.path.join(d, 'boot_' + tag),
                        'insns=%d~%d:exit' % (BOOT_INSNS, BOOT_INSNS + 10000000), '--timeout', '900',
                        '--qemu', QEMU], env=env, stdout=out, stderr=subprocess.STDOUT)
    return FR.load(frames) if os.path.isdir(frames) else []


def boot_check(d, target):
    a, b = normal_boot(d, os.path.join(d, 'saved.bin'), 'saved'), normal_boot(d, target, 'release')
    same = len(a) == len(b) and all(x[2] == y[2] for x, y in zip(a, b))
    return same and len(a) > 0, 'normal boot of the flashed image: %d screens, release image: %d, %s' % (
        len(a), len(b), 'identical' if same else 'DIFFERENT')


def main():
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    work, imgs = sys.argv[1], [os.path.abspath(p) for p in sys.argv[2:]]
    os.makedirs(work, exist_ok=True)
    boot, ok = imgs[0], True
    print('start: %s (%s)' % (imgs[0], version(imgs[0])))
    for n, target in enumerate(imgs[1:], 1):
        good, why, d = rung(work, n, boot, target)
        print('rung %d: %s -> %s: %s  [%s]' % (n, version(boot), version(target), 'OK' if good else 'FAIL', why))
        print('        %s' % d)
        if good:
            good, why = boot_check(d, target)
            print('        %s: %s' % ('OK' if good else 'FAIL', why))
        if not good:
            ok = False
            break
        boot = os.path.join(d, 'saved.bin')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
