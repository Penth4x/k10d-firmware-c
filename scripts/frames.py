#!/usr/bin/env python3
"""frames.py -- the screens a run showed (qemu-frn FRN_FRAMES) and how two runs' screens differ.

qemu-frn with FRN_FRAMES=<dir> saves every screen the firmware shows, in guest time: frame_NNNN.ppm and a
line "NNNN <icount> <hash> a=<layer A> b=<layer B> alpha=<B's alpha plane>" in <dir>/frames.txt. Screens
are compared as a SEQUENCE (the n-th screen stock showed vs the n-th the candidate showed), never by
time: the builds run at different instruction counts.

  python3 frames.py diff <stock_dir> <cand_dir>      the first differing screen, described in text

Pixel (x, y) of a layer lives at: Y byte base + y*640 + x, Cb/Cr at base + 0x4b000/0x5dc00 + (y/2)*320 + x/2;
layer B's 4-bit alpha (0 = transparent) at alpha + y*320 + x/2 (high nibble = even x).
"""
import os, re, sys

W, H = 640, 480


def load(d):
    """[(n, icount, hash, {'a':..,'b':..,'alpha':..})] of a frames dir ([] when there is none)"""
    p = os.path.join(d, 'frames.txt')
    out = []
    if not os.path.exists(p): return out
    for l in open(p):
        m = re.match(r'(\d+) (\d+) ([0-9a-f]+)(.*)', l)
        if not m: continue
        lay = {k: int(v, 16) for k, v in re.findall(r'(\w+)=([0-9a-f]+)', m.group(4))}
        out.append((int(m.group(1)), int(m.group(2)), m.group(3), lay))
    return out


def skipped_screens():
    """FRN_SKIP_SCREENS=11,14: screens whose CONTENT differs but which are set aside (a case the fix loop has
    failed on repeatedly), so the first difference AFTER them is worked on. A missing screen is never skipped."""
    return {int(x) for x in os.environ.get('FRN_SKIP_SCREENS', '').replace(' ', '').split(',') if x.isdigit()}


def first_diff(stock, cand):
    """index of the first screen that differs (or that one side never showed), None when the candidate
    showed exactly stock's screens -- ignoring content differences of FRN_SKIP_SCREENS"""
    skip = skipped_screens()
    for j in range(max(len(stock), len(cand))):
        if j >= len(stock) or j >= len(cand):
            return j
        if stock[j][2] != cand[j][2] and j not in skip:
            return j
    return None


def rgb(d, n):
    """the frame's pixels as a flat bytes object (R, G, B per pixel), or None"""
    p = os.path.join(d, 'frame_%04d.ppm' % n)
    if not os.path.exists(p): return None
    with open(p, 'rb') as fh:
        data = fh.read()
    m = re.match(rb'P6\s+(\d+)\s+(\d+)\s+255\s', data)
    return data[m.end():] if m else None


def bbox(pa, pb):
    """bounding box (x0, y0, x1, y1) and count of the pixels that differ"""
    x0 = y0 = 10 ** 9; x1 = y1 = -1; cnt = 0
    for y in range(H):
        ra, rb = pa[y * W * 3:(y + 1) * W * 3], pb[y * W * 3:(y + 1) * W * 3]
        if ra == rb: continue
        for x in range(W):
            if ra[3 * x:3 * x + 3] != rb[3 * x:3 * x + 3]:
                cnt += 1
                x0 = min(x0, x); x1 = max(x1, x); y0 = min(y0, y); y1 = max(y1, y)
    return (x0, y0, x1, y1) if cnt else None, cnt


RAMP = ' .:-=+*#%@'


def ascii(px, box, cols=64):
    """the box as characters (luminance), at most `cols` wide -- enough to tell text from stripes or blank"""
    x0, y0, x1, y1 = box
    w, h = x1 - x0 + 1, y1 - y0 + 1
    sx = max(1, -(-w // cols)); sy = max(1, sx * 2)                # characters are about twice as tall as wide
    rows = []
    for y in range(y0, y1 + 1, sy):
        r = ''
        for x in range(x0, x1 + 1, sx):
            o = (y * W + x) * 3
            lum = (299 * px[o] + 587 * px[o + 1] + 114 * px[o + 2]) // 1000
            r += RAMP[lum * (len(RAMP) - 1) // 255]
        rows.append(r.rstrip())
    return rows[:30]


def diffmap(pa, pb, box, cols=64):
    """the box with X where (some pixel of the character cell) differs, . where both builds agree"""
    x0, y0, x1, y1 = box
    sx = max(1, -(-(x1 - x0 + 1) // cols)); sy = max(1, sx * 2)
    rows = []
    for y in range(y0, y1 + 1, sy):
        r = ''
        for x in range(x0, x1 + 1, sx):
            d = any(pa[o:o + 3] != pb[o:o + 3] for yy in range(y, min(y + sy, y1 + 1)) for xx in range(x, min(x + sx, x1 + 1))
                    for o in [(yy * W + xx) * 3])
            r += 'X' if d else '.'
        rows.append(r)
    return rows[:30]


def addresses(lay, x, y):
    """the framebuffer bytes behind pixel (x, y) in one build: brightness (Y) and colour (Cb, Cr) of each layer,
    and layer B's alpha -- a colour-only difference (e.g. magenta where stock is black) is in Cb/Cr, not Y"""
    out = {}
    c = (y // 2) * (W // 2) + x // 2                   # 4:2:0 -- one Cb and one Cr byte per 2x2 pixels
    if lay.get('b'):
        out['layer B (overlay) Y'] = lay['b'] + y * W + x
        out['layer B Cb'] = lay['b'] + 0x4b000 + c
        out['layer B Cr'] = lay['b'] + 0x5dc00 + c
    if lay.get('alpha'): out['layer B alpha (nibble %s)' % ('high' if x % 2 == 0 else 'low')] = lay['alpha'] + y * (W // 2) + x // 2
    if lay.get('a'):
        out['layer A (background) Y'] = lay['a'] + y * W + x
        out['layer A Cb'] = lay['a'] + 0x4b000 + c
        out['layer A Cr'] = lay['a'] + 0x5dc00 + c
    return out


def regions(pa, pb, cell=8, top=3):
    """the differing pixels grouped into separate areas (8x8 cells that touch), biggest first:
    [((x0, y0, x1, y1), pixel count, first differing pixel)]"""
    cw, ch = W // cell, H // cell
    cnt = {}; first = {}; box = {}
    for y in range(H):
        ra, rb = pa[y * W * 3:(y + 1) * W * 3], pb[y * W * 3:(y + 1) * W * 3]
        if ra == rb: continue
        for x in range(W):
            if ra[3 * x:3 * x + 3] != rb[3 * x:3 * x + 3]:
                c = (x // cell, y // cell)
                cnt[c] = cnt.get(c, 0) + 1; first.setdefault(c, (x, y))
                b_ = box.get(c, (x, y, x, y)); box[c] = (min(b_[0], x), min(b_[1], y), max(b_[2], x), max(b_[3], y))
    seen, out = set(), []
    for c0 in sorted(cnt, key=lambda c: (c[1], c[0])):
        if c0 in seen: continue
        comp, todo = [], [c0]; seen.add(c0)
        while todo:
            c = todo.pop(); comp.append(c)
            for d in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (-1, -1), (1, -1), (-1, 1)):
                n = (c[0] + d[0], c[1] + d[1])
                if n in cnt and n not in seen: seen.add(n); todo.append(n)
        bx = (min(box[c][0] for c in comp), min(box[c][1] for c in comp), max(box[c][2] for c in comp), max(box[c][3] for c in comp))
        fp = min((first[c] for c in comp), key=lambda p: (p[1], p[0]))
        out.append((bx, sum(cnt[c] for c in comp), fp))
    out.sort(key=lambda r: -r[1])
    return out, sum(cnt.values())


def describe(sd, cd, stock=None, cand=None):
    """text for the first differing screen: which, where (each separate differing area), what each looks like
    on both sides, and the framebuffer addresses of a pixel inside it (who_drew follows them to the code)"""
    stock = stock if stock is not None else load(sd)
    cand = cand if cand is not None else load(cd)
    j = first_diff(stock, cand)
    if j is None: return None, 'the candidate showed exactly the screens stock showed (%d)' % len(stock)
    if j >= len(cand):
        return j, ('SCREEN %d: stock shows a new screen here (at icount %d) but the candidate NEVER shows another '
                   'screen after its screen %d -- it stopped drawing (hung or crashed, or the event that redraws '
                   'never came).' % (j, stock[j][1], j - 1))
    if j >= len(stock):
        return j, 'SCREEN %d: the candidate shows an extra screen stock never shows (icount %d).' % (j, cand[j][1])
    pa, pb = rgb(sd, j), rgb(cd, j)
    if pa is None or pb is None: return j, 'SCREEN %d differs (pixels unavailable)' % j
    regs, total = regions(pa, pb)
    out = ['SCREEN %d differs: stock showed it at icount %d, the candidate at icount %d. %d pixels differ, in %d '
           'separate area(s) (640x480 screen, x right, y down); the biggest:' % (j, stock[j][1], cand[j][1], total, len(regs))]
    for k, ((x0, y0, x1, y1), n, px) in enumerate(regs[:3]):
        pad = 3
        view = (max(0, x0 - pad), max(0, y0 - pad), min(W - 1, x1 + pad), min(H - 1, y1 + pad))
        o = (px[1] * W + px[0]) * 3
        out.append('\nAREA %d: x %d..%d, y %d..%d, %d pixels differ. First differing pixel (%d, %d): stock RGB %s, '
                   'candidate RGB %s. As characters (brightness " .:-=+*#%%@"), stock then candidate:'
                   % (k + 1, x0, x1, y0, y1, n, px[0], px[1], tuple(pa[o:o + 3]), tuple(pb[o:o + 3])))
        out += ['  stock     |' + r for r in ascii(pa, view, 48)] + ['  candidate |' + r for r in ascii(pb, view, 48)]
        out += ['  differs   |' + r for r in diffmap(pa, pb, view, 48)]
        for side, lay in (('stock', stock[j][3]), ('candidate', cand[j][3])):
            ad = addresses(lay, *px)
            out.append('  %s framebuffer byte ADDRESSES of (%d, %d) (addresses, not values): %s' % (side, px[0], px[1], ', '.join('%s 0x%08x' % kv for kv in ad.items()) or 'unknown'))
        out.append('  who_drew(%d, %d, %d) names the code that last wrote them in each build.' % (j, px[0], px[1]))
    if len(regs) > 3: out.append('\n(%d smaller areas not shown)' % (len(regs) - 3))
    return j, '\n'.join(out)


def compare_change(sd, cd_before, cd_after, screen_n):
    """factual before-vs-after pixel & luminance delta on screen_n compared against stock.
    Returns a concise multi-line string, or None if any frame is unavailable."""
    ps = rgb(sd, screen_n)
    pb = rgb(cd_before, screen_n)
    pa = rgb(cd_after, screen_n)
    if ps is None or pb is None or pa is None or not (len(ps) == len(pb) == len(pa) == W * H * 3):
        return None
    changed = fixed = newly_diff = closer = farther = 0
    for o in range(0, len(ps), 3):
        b0, b1, b2 = pb[o], pb[o + 1], pb[o + 2]
        a0, a1, a2 = pa[o], pa[o + 1], pa[o + 2]
        if a0 == b0 and a1 == b1 and a2 == b2:
            continue
        changed += 1
        s0, s1, s2 = ps[o], ps[o + 1], ps[o + 2]
        b_eq = (b0 == s0 and b1 == s1 and b2 == s2)
        a_eq = (a0 == s0 and a1 == s1 and a2 == s2)
        if not b_eq and a_eq:
            fixed += 1
        elif b_eq and not a_eq:
            newly_diff += 1
        else:
            db = abs(b0 - s0) + abs(b1 - s1) + abs(b2 - s2)
            da = abs(a0 - s0) + abs(a1 - s1) + abs(a2 - s2)
            if da < db:
                closer += 1
            elif da > db:
                farther += 1
    if changed == 0:
        return 'SCREEN CHANGE on screen %d (before -> after this edit): 0 pixels changed on screen.' % screen_n
    lines = [
        'SCREEN CHANGE on screen %d (before -> after this edit): %d pixels changed '
        '(%d now match stock, %d newly differ, %d moved closer to stock RGB, %d moved farther).'
        % (screen_n, changed, fixed, newly_diff, closer, farther)
    ]
    regs, _ = regions(ps, pa)
    for k, ((x0, y0, x1, y1), _, _) in enumerate(regs[:3]):
        min_b = min_a = min_s = 255
        max_b = max_a = max_s = 0
        area_changed = 0
        for y in range(y0, y1 + 1):
            row = y * W * 3
            for x in range(x0, x1 + 1):
                o = row + x * 3
                if pa[o:o + 3] != pb[o:o + 3]:
                    area_changed += 1
                lb = (299 * pb[o] + 587 * pb[o + 1] + 114 * pb[o + 2]) // 1000
                la = (299 * pa[o] + 587 * pa[o + 1] + 114 * pa[o + 2]) // 1000
                ls = (299 * ps[o] + 587 * ps[o + 1] + 114 * ps[o + 2]) // 1000
                if lb < min_b: min_b = lb
                if lb > max_b: max_b = lb
                if la < min_a: min_a = la
                if la > max_a: max_a = la
                if ls < min_s: min_s = ls
                if ls > max_s: max_s = ls
        rng_b, rng_a, rng_s = max_b - min_b, max_a - min_a, max_s - min_s
        if area_changed and rng_s >= 30 and rng_a > rng_b + 15:
            lines.append(
                '  AREA %d (x %d..%d, y %d..%d): detail/glyphs now drawn where before was flatter '
                '(luma range %d -> %d, stock %d; %d pixels changed); remaining differences are in alpha/colour/brightness.'
                % (k + 1, x0, x1, y0, y1, rng_b, rng_a, rng_s, area_changed))
    return '\n'.join(lines)


if __name__ == '__main__':
    if len(sys.argv) == 4 and sys.argv[1] == 'diff':
        print(describe(sys.argv[2], sys.argv[3])[1])
    else:
        print(__doc__)
