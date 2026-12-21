#!/usr/bin/env python3
"""frdis.py <hexVA> [endVA|+len] — disassemble original FR bytes from FWDC162B.BIN.

Mirrors qemu-frn/target/frn/op_helper.c decode (the booting emulator's FR60Lite decoder,
the authoritative reference). Enough opcodes to read a function's register setup — the
point is recovering decompiler-dropped r5/r6 args at call sites (B-3 class).
"""
import sys, struct, os, re
# K10D_BIN lets a caller point the decoder at a different FWDC162B.BIN-format image (e.g. this
# build's cpu/out/candidate_FWDC162B.BIN) to disassemble the RECOMPILED code at its packed VA with
# the exact same decoder as the stock image -- the basis of a dialect-free orig-vs-recompiled diff.
FW = open(os.environ.get("K10D_BIN", "/home/memorai/k10d-re/FWDC162B.BIN"), "rb").read()
# K10D_BASE: file offset = VA - BASE. Main CPU 0x10000000; the companion CPU's flash (VA 0xC0000)
# sits at file offset 0x800000, so K10D_BASE=-0x740000 decodes companion code from the same image.
BASE = int(os.environ.get("K10D_BASE", "0x10000000"), 0)
def r16(a): o=a-BASE; return (FW[o]<<8)|FW[o+1]
def r32(a): o=a-BASE; return struct.unpack(">I", FW[o:o+4])[0]
def sx8(v): return v-0x100 if v&0x80 else v

VA2NAME={}
hdr=re.compile(r'@k10d\s+([A-Za-z0-9_]+)\s+@\s+(0x[0-9a-fA-F]+)')
root=os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),"cpu","src")
for dp,_,fns in os.walk(root):
    for fn in fns:
        if fn.endswith(".c") or fn.endswith(".c.handasm"):
            try: t=open(os.path.join(dp,fn),encoding="latin-1").read()
            except OSError: continue
            for m in hdr.finditer(t):
                VA2NAME[int(m.group(2),16)]=m.group(1)
def nm(a): return VA2NAME.get(a,"")

def dis1(pc):
    w=r16(pc); hi8=(w>>8)&0xff; t12=(w>>4)&0xfff; ri=w&0xf; rj=(w>>4)&0xf; xc=(w>>4)&0xf
    td=w&0xff; op=hi8; hi4=(w>>12)&0xf
    R=lambda n:f"r{n}"
    if t12==0x9F8: imm=r32(pc+2); t=nm(imm); return (f"ldi:32 #0x{imm:08x}{' <'+t+'>' if t else ''},{R(ri)}",6)
    if hi8==0x9B: xl=r16(pc+2); return (f"ldi:20 #0x{((xc<<16)|xl)&0xfffff:x},{R(ri)}",4)
    if t12==0x970: return (f"jmp @{R(ri)}",2)
    if t12==0x9F0: return (f"jmp:d @{R(ri)}",2)
    if t12==0x971: return (f"call @{R(ri)}",2)
    if t12==0x9F1: return (f"call:d @{R(ri)}",2)
    if t12==0x070: return (f"ld @r15+,{R(ri)}",2)
    if t12==0x170: return (f"st {R(ri)},@-r15",2)
    if t12==0x078: return (f"ld @r15+,sr{ri}",2)
    if t12==0x178: return (f"st sr{ri},@-r15",2)
    if w==0x9720: return ("ret",2)
    if w==0x9F20: return ("ret:d",2)
    if w==0x9730: return ("reti",2)
    if w==0x9FA0: return ("nop",2)
    if w==0x9F90: return ("leave",2)
    if w==0x1790: return ("st ps,@-r15",2)
    if w==0x0790: return ("ld @r15+,ps",2)
    if t12==0x97A: return (f"extsh {R(ri)}",2)
    if t12==0x97B: return (f"extuh {R(ri)}",2)
    if t12==0x978: return (f"extsb {R(ri)}",2)
    if t12==0x979: return (f"extub {R(ri)}",2)
    if hi4==0xE or hi4==0xF:
        op_b=(w>>8)&0xf; disp=sx8(td); tgt=pc+2+disp*2
        # condition field per qemu-frn cond() (op_helper.c) and Ghidra's FujitsuFR fr.sinc. This table
        # had 2..7 scrambled (eq/ne printed for cc 6/7, c/nc/n/p for 2..5) from its creation until
        # d338: a 0xF7 BP:D loop test read as BNE:D, hiding an off-by-one in decompiled C.
        cc={0:"ra",1:"no",2:"eq",3:"ne",4:"c",5:"nc",6:"n",7:"p",8:"v",9:"nv",0xA:"lt",0xB:"ge",0xC:"le",0xD:"gt",0xE:"ls",0xF:"hi"}.get(op_b,str(op_b))
        d="d " if hi4==0xF else ""
        return (f"b{cc}:{d}0x{tgt:08x}",2)
    if (w>>11)==0x1A: d=w&0x7ff; d=d-0x800 if d&0x400 else d; return (f"call 0x{pc+2+d*2:08x}",2)
    if (w>>11)==0x1B: d=w&0x7ff; d=d-0x800 if d&0x400 else d; return (f"call:d 0x{pc+2+d*2:08x}",2)
    if op==0x8B: return (f"mov {R(rj)},{R(ri)}",2)
    if op==0xB7: return (f"mov sr{rj},{R(ri)}",2)
    if op==0xA6: return (f"add {R(rj)},{R(ri)}",2)
    if op==0xA4: return (f"add #{xc},{R(ri)}",2)
    if op==0xA5: return (f"add2 #{-16+xc},{R(ri)}",2)
    if op==0xA2: return (f"addn {R(rj)},{R(ri)}",2)
    if op==0xA0: return (f"addn #{xc},{R(ri)}",2)
    if op==0xA1: return (f"addn2 #{-16+xc},{R(ri)}",2)
    if op==0xAC: return (f"sub {R(rj)},{R(ri)}",2)
    if op==0xAE: return (f"subn {R(rj)},{R(ri)}",2)
    if op==0xAA: return (f"cmp {R(rj)},{R(ri)}",2)
    if op==0xA8: return (f"cmp #{xc},{R(ri)}",2)
    if op==0xA9: return (f"cmp2 #{-16+xc},{R(ri)}",2)
    if op==0x82: return (f"and {R(rj)},{R(ri)}",2)
    if op==0x92: return (f"or {R(rj)},{R(ri)}",2)
    if op==0x9A: return (f"eor {R(rj)},{R(ri)}",2)
    # FR memory-logic (read-modify-write to memory): Rj op @Ri, word/half/byte.
    # qemu op_helper.c op 0x84-0x9e. These are common in flag/MMIO RMW code; frdis was blind
    # to them (printed .word), so frdis-based set_flg/clear_flg checkers missed real RMW ops.
    if op==0x84: return (f"and {R(rj)},@{R(ri)}",2)
    if op==0x85: return (f"andh {R(rj)},@{R(ri)}",2)
    if op==0x86: return (f"andb {R(rj)},@{R(ri)}",2)
    if op==0x94: return (f"or {R(rj)},@{R(ri)}",2)
    if op==0x95: return (f"orh {R(rj)},@{R(ri)}",2)
    if op==0x96: return (f"orb {R(rj)},@{R(ri)}",2)
    if op==0x9C: return (f"eor {R(rj)},@{R(ri)}",2)
    if op==0x9D: return (f"eorh {R(rj)},@{R(ri)}",2)
    if op==0x9E: return (f"eorb {R(rj)},@{R(ri)}",2)
    # FR bit ops on a memory byte: #u4,@Ri (low/high nibble). qemu op 0x80/81/90/91/98/99/88/89.
    if op==0x80: return (f"bandl #{xc},@{R(ri)}",2)
    if op==0x81: return (f"bandh #{xc},@{R(ri)}",2)
    if op==0x90: return (f"borl #{xc},@{R(ri)}",2)
    if op==0x91: return (f"borh #{xc},@{R(ri)}",2)
    if op==0x98: return (f"beorl #{xc},@{R(ri)}",2)
    if op==0x99: return (f"beorh #{xc},@{R(ri)}",2)
    if op==0x88: return (f"btstl #{xc},@{R(ri)}",2)
    if op==0x89: return (f"btsth #{xc},@{R(ri)}",2)
    if hi4==0xC: return (f"ldi:8 #0x{(w>>4)&0xff:x},{R(ri)}",2)
    if op==0x04: return (f"ld @{R(rj)},{R(ri)}",2)
    if op==0x00: return (f"ld @(r13,{R(rj)}),{R(ri)}",2)
    if hi4==0x2: return (f"ld @(r14,{sx8((w>>4)&0xff)*4}),{R(ri)}",2)
    if op==0x03: return (f"ld @(r15,{xc*4}),{R(ri)}",2)
    if op==0x05: return (f"lduh @{R(rj)},{R(ri)}",2)
    if op==0x01: return (f"lduh @(r13,{R(rj)}),{R(ri)}",2)
    if hi4==0x4: return (f"lduh @(r14,{sx8((w>>4)&0xff)*2}),{R(ri)}",2)
    if op==0x06: return (f"ldub @{R(rj)},{R(ri)}",2)
    if op==0x02: return (f"ldub @(r13,{R(rj)}),{R(ri)}",2)
    if hi4==0x6: return (f"ldub @(r14,{sx8((w>>4)&0xff)}),{R(ri)}",2)
    if op==0x14: return (f"st {R(ri)},@{R(rj)}",2)
    if op==0x10: return (f"st {R(ri)},@(r13,{R(rj)})",2)
    if hi4==0x3: return (f"st {R(ri)},@(r14,{sx8((w>>4)&0xff)*4})",2)
    if op==0x13: return (f"st {R(ri)},@(r15,{xc*4})",2)
    if op==0x15: return (f"sth {R(ri)},@{R(rj)}",2)
    if op==0x11: return (f"sth {R(ri)},@(r13,{R(rj)})",2)
    if hi4==0x5: return (f"sth {R(ri)},@(r14,{sx8((w>>4)&0xff)*2})",2)
    if op==0x16: return (f"stb {R(ri)},@{R(rj)}",2)
    if op==0x12: return (f"stb {R(ri)},@(r13,{R(rj)})",2)
    if hi4==0x7: return (f"stb {R(ri)},@(r14,{sx8((w>>4)&0xff)})",2)
    if op==0x8C: return (f"ldm0 (0x{td:02x})",2)
    if op==0x8D: return (f"ldm1 (0x{td:02x})",2)
    if op==0x8E: return (f"stm0 (0x{td:02x})",2)
    if op==0x8F: return (f"stm1 (0x{td:02x})",2)
    if op==0x0F: return (f"enter #{td*4}",2)
    if op==0xB4: return (f"lsl #{xc},{R(ri)}",2)
    if op==0xB5: return (f"lsl #{xc+16},{R(ri)}",2)
    if op==0xB0: return (f"lsr #{xc},{R(ri)}",2)
    if op==0xB1: return (f"lsr #{xc+16},{R(ri)}",2)
    if op==0xB8: return (f"asr #{xc},{R(ri)}",2)
    if op==0xB6: return (f"lsl {R(rj)},{R(ri)}",2)
    if op==0xB2: return (f"lsr {R(rj)},{R(ri)}",2)
    x = _ext(pc, w)
    if x: return (x, 2)
    return (f".word 0x{w:04x}",2)

# Opcode groups merged in from the retired k10d-re/frdis.py fork (d338): the two decoders had
# diverged, each missing groups the other had (this one lacked the div steps, mul*, addsp,
# ccr/ilm ops, int, dmov, special-register moves...). ONE decoder now; anything reaching here is
# tried against these tables before being declared undefined.
def _ext(pc, w):
    hi8=(w>>8)&0xff; t12=(w>>4)&0xfff; ri=w&0xf; rj=(w>>4)&0xf; td=w&0xff
    R=lambda n:f"r{n}"
    fw={0x9720:'ret',0x9F20:'ret:d',0x9730:'reti',0x9FA0:'nop',0x9F90:'leave',
        0x0790:'ld @r15+,ps',0x1790:'st ps,@-r15',0x9F60:'div3',0x9F70:'div4s',0x9F30:'u_inte'}
    if w in fw: return fw[w]
    one={0x970:'jmp @%s',0x9F0:'jmp:d @%s',0x971:'call @%s',0x9F1:'call:d @%s',0x070:'ld @r15+,%s',
         0x170:'st %s,@-r15',0x171:'mov ps,%s',0x071:'mov %s,ps'}
    if t12 in one: return one[t12]%R(ri)
    if t12==0x078: return 'ld @r15+,sr%d'%ri
    if t12==0x178: return 'st sr%d,@-r15'%ri
    ext={0x974:'div0s',0x975:'div0u',0x976:'div1',0x977:'div2',0x978:'extsb',0x979:'extub',
         0x97A:'extsh',0x97B:'extuh',0x97C:'srch0',0x97D:'srch1'}
    if t12 in ext: return '%s %s'%(ext[t12],R(ri))
    two={0xAF:'mul',0xAB:'mulu',0xBF:'mulh',0xBB:'muluh'}
    if hi8 in two: return '%s %s,%s'%(two[hi8],R(rj),R(ri))
    bit={0x80:'bandl',0x81:'bandh',0x90:'borl',0x91:'borh',0x98:'beorl',0x99:'beorh',0x88:'btstl',0x89:'btsth'}
    if hi8 in bit: return '%s #0x%x,@%s'%(bit[hi8],rj,R(ri))
    if hi8==0xB7: return 'mov sr%d,%s'%(rj,R(ri))
    if hi8==0xB3: return 'mov %s,sr%d'%(R(ri),rj)
    if hi8==0x1F: return 'int #0x%x'%td
    # direct-address moves: the 8-bit field is SCALED by the access size (word x4, half x2, byte x1)
    # to the byte address FASM writes (DMOV @0x90,R13 = 0x0824). Verified by FASM round-trip d338;
    # the unscaled form printed a different address than the instruction accesses.
    dmov={0x08:('dmov',4,'@{a},r13'),0x18:('dmov',4,'r13,@{a}'),0x0C:('dmov',4,'@{a},@r13+'),0x1C:('dmov',4,'@r13+,@{a}'),
          0x0B:('dmov',4,'@{a},@-r15'),0x1B:('dmov',4,'@r15+,@{a}'),
          0x09:('dmovh',2,'@{a},r13'),0x19:('dmovh',2,'r13,@{a}'),0x0D:('dmovh',2,'@{a},@r13+'),0x1D:('dmovh',2,'@r13+,@{a}'),
          0x0A:('dmovb',1,'@{a},r13'),0x1A:('dmovb',1,'r13,@{a}'),0x0E:('dmovb',1,'@{a},@r13+'),0x1E:('dmovb',1,'@r13+,@{a}')}
    if hi8 in dmov:
        mn, sc, ops = dmov[hi8]; return '%s %s' % (mn, ops.format(a='0x%x' % (td * sc)))
    if hi8==0x83: return 'andccr #0x%x'%td
    if hi8==0x93: return 'orccr #0x%x'%td
    if hi8==0x87: return 'stilm #0x%x'%td
    if hi8==0xA3: return 'addsp #%d'%(sx8(td)*4)
    if hi8==0x8A: return 'xchb @%s,%s'%(R(rj),R(ri))
    if hi8==0xBC: return 'ldres @%s+,#%d'%(R(ri),rj)          # resource load (u4)
    if hi8==0xBD: return 'stres #%d,@%s+'%(rj,R(ri))          # resource store (u4)
    reg={0xA7:'addc',0xAD:'subc',0xBA:'asr'}
    if hi8 in reg: return '%s %s,%s'%(reg[hi8],R(rj),R(ri))
    if hi8==0xB9: return 'asr #%d,%s'%(rj+16,R(ri))      # asr2: shift 16..31
    return None

# ---- control-flow view: the ONE place instruction length / transfer kind / target is decided.
# harvest_asm (extent, relative-transfer emission) and catalog_check (fall-through, branch-into,
# return sites) both use this; they used to carry private partial decoders that could disagree.
def flow(pc):
    """-> (kind, target, delayed, length)
    kind: 'ret' (ret/ret:d/reti), 'jmp' (jmp @ri), 'bra' (unconditional bra), 'bcc' (conditional),
          'call' (call label12), 'callr' (call @ri), 'other'.
    target: absolute destination for bra/bcc/call label forms, else None.
    delayed: True for the :D forms (the next instruction executes before the transfer)."""
    w = r16(pc); hi8 = w >> 8; t12 = (w >> 4) & 0xFFF
    L = 6 if t12 == 0x9F8 else 4 if hi8 == 0x9B else 2
    if w in (0x9720, 0x9730): return ('ret', None, False, L)
    if w == 0x9F20: return ('ret', None, True, L)
    if t12 in (0x970, 0x9F0): return ('jmp', None, t12 == 0x9F0, L)
    if t12 in (0x971, 0x9F1): return ('callr', None, t12 == 0x9F1, L)
    if 0xE0 <= hi8 <= 0xFF:
        tgt = pc + 2 + sx8(w & 0xFF) * 2
        return ('bra' if hi8 in (0xE0, 0xF0) else 'bcc', tgt, hi8 >= 0xF0, L)
    if 0xD0 <= hi8 <= 0xDF:
        d = w & 0x7FF; d = d - 0x800 if d & 0x400 else d
        return ('call', pc + 2 + d * 2, hi8 >= 0xD8, L)
    return ('other', None, False, L)

def main():
    va=int(sys.argv[1],16)
    if len(sys.argv)>2:
        a=sys.argv[2]
        end=va+int(a[1:],0) if a.startswith("+") else int(a,16)
    else:
        end=va+0x80
    pc=va
    while pc<end:
        t,sz=dis1(pc)
        print(f"  {pc:08x}: {t}")
        pc+=sz

if __name__=="__main__": main()
