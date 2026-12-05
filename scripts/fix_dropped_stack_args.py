#!/usr/bin/env python3
"""fix_dropped_stack_args.py — calls whose STACK arguments Ghidra wrote but never passed.

fcc passes arguments 5.. on the stack at @r15, @(r15,4), ... Ghidra shows those as stores through an
alias of the outgoing-argument area (`puVar15 = (uint32_t *)auStack_34; ... *puVar15 = x;
puVar15[1] = y;`) and — for calls through a raw code address, which have no prototype — emits only
the four register arguments. In C the stores land in a dead local; the callee reads garbage
(init_camera_pipeline_objects -> 0x104e07ca stored field +0x2c = 0x20; t31 #6807).

For each call `(*(code *)0xADDR)(a,b,c,d)` with exactly 4 arguments, preceded (since the previous
statement that calls anything) by stores `*P = v`, `P[k] = v`, `*(uint8_t *)((int)P + 4k+3) = v`
through a local alias P of a frame buffer: the number of stack slots the STOCK callee reads (its
`ld @(r14,4+4i)` after `enter`, or `ld @(r15,4i)` before any push) decides how many arguments are
appended; slot i is P[i] (or the byte expression when only its low byte was written).
  fix_dropped_stack_args.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, '/home/memorai/k10d-re/harness2')
import frdis
from emit_tree import split_args

def stock_stack_slots(va):
    """number of incoming stack-argument slots the function at va reads (0 if none / unknown)"""
    # enter #n: (r15-4) <- r14, r14 <- r15-4. With `pushed` bytes pushed before it, r14 = entry_sp -
    # pushed - 4, so incoming slot i (entry_sp + 4i) is @(r14, pushed + 4 + 4i). (init_buffer_pool_context's
    # 0x10546f88 pushes r8 and sr1: @(r14,12) is slot 0, not slot 2.)
    pc, framed, pushed, slots = va, False, 0, set()
    for _ in range(200):
        t, L = frdis.dis1(pc); pc += L
        if not framed and (t.startswith('st sr1,@-r15') or re.match(r'st r\d+,@-r15', t)): pushed += 4; continue
        if t.startswith('stm'):
            mm = re.search(r'\(0x([0-9a-f]+)\)', t)
            if mm and not framed: pushed += 4 * bin(int(mm.group(1), 16)).count('1')
            continue
        m = re.match(r'enter #(\d+)', t)
        if m: framed = True; continue
        m = re.match(r'ld @\(r14,(\d+)\),', t)
        if m and framed:
            o = int(m.group(1)) - pushed - 4
            if o >= 0: slots.add(o // 4)
        m = re.match(r'ld @\(r15,(\d+)\),', t)
        if m and not framed:
            o = int(m.group(1)) - pushed
            if o >= 0: slots.add(o // 4)
        if t.startswith(('ret', 'jmp')): break
    return (max(slots) + 1) if slots else 0

def main():
    apply = '--apply' in sys.argv
    tot = 0; rows = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        if '(*(code *)0x' not in t: continue
        aliases = set(re.findall(r'\b(\w+)\s*=\s*\([\w ]+\*\)\s*&?\s*(?:auStack_\w+|stk_frame|acStack_\w+|\(\(uint8_t \*\)stk_frame[^;]*\))\s*;', t))
        if not aliases: continue
        lines = t.split('\n'); edits = []
        for i, l in enumerate(lines):
            m = re.search(r'\(\*\(code \*\)0x([0-9a-f]{8})(?:/\*ROM\*/)?\)\(', l)
            if not m: continue
            a = m.end(); j, d = a, 1
            while j < len(l) and d:
                d += (l[j] == '(') - (l[j] == ')'); j += 1
            if d: continue
            args = split_args(l[a:j - 1])
            if len(args) != 4: continue
            # stores through an alias since the previous line that calls anything
            slots = {}
            for k in range(i - 1, max(-1, i - 40), -1):
                s = lines[k]
                if re.search(r'\b\w+\s*\(', re.sub(r'\((?:\w+ ?\*?)+\)', '', s)) and not re.search(r'^\s*(if|while|for)\b', s):
                    break
                for P in aliases:
                    mm = re.match(r'\s*\*%s\s*=\s*(.+);\s*$' % P, s)
                    if mm: slots.setdefault(0, ('w', '*%s' % P)); continue
                    mm = re.match(r'\s*%s\[(\d+)\]\s*=\s*(.+);\s*$' % P, s)
                    if mm: slots.setdefault(int(mm.group(1)), ('w', '%s[%s]' % (P, mm.group(1)))); continue
                    mm = re.match(r'\s*\*\(uint8_t \*\)\(\(int\)%s \+ (\d+)\)\s*=\s*(.+);\s*$' % P, s)
                    if mm and int(mm.group(1)) % 4 == 3:
                        slots.setdefault(int(mm.group(1)) // 4, ('b', '*(uint8_t *)((int)%s + %s)' % (P, mm.group(1))))
            if not slots: continue
            n = stock_stack_slots(int(m.group(1), 16))
            if n == 0: continue
            extra = []
            for s_ in range(n):
                if s_ not in slots: extra = None; break
                extra.append(slots[s_][1])
            if extra is None:
                rows.append('  GAP  %s:%d  callee 0x%s reads %d slot(s), written %s' % (os.path.basename(p), i + 1, m.group(1), n, sorted(slots)))
                continue
            edits.append((i, a, j - 1, args + extra))
            rows.append('  FIX  %s:%d  0x%s +%d stack arg(s)' % (os.path.basename(p), i + 1, m.group(1), n))
        if edits:
            for i, a, b, args in edits:
                lines[i] = lines[i][:a] + ','.join(x.strip() for x in args) + lines[i][b:]
            tot += len(edits)
            if apply: open(p, 'w', encoding='utf-8').write('\n'.join(lines))
    for r in rows: print(r)
    print('fix_dropped_stack_args: %d call(s) given their stack arguments%s' % (tot, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
