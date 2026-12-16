#!/usr/bin/env python3
"""Bit-for-bit validation of gnu-compat/runtime/ieee754_softfloat.c against stock
Fujitsu FR lib911 routines (0x1054421e..0x10544bd6) inside qemu-system-frn.

Compiles a tiny baremetal FR30 test driver linked with ieee754_softfloat.c into
SDRAM (0x81000000), maps stock FWDC162B.BIN at 0x10000000 via -bios, and invokes
each stock ROM routine and our C replacement on the exact same vectors (normals,
+0/-0, denormals/FTZ, NaN/Inf/payloads, rounding ties, overflow/saturation,
negative-to-unsigned, and pseudo-random inputs).

Exit 0 iff ALL 18 routines have 0 mismatches vs stock.
"""
import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOLCHAIN = os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")
GCC = os.path.join(TOOLCHAIN, "bin", "fr30-elf-gcc")
OBJCOPY = os.path.join(TOOLCHAIN, "bin", "fr30-elf-objcopy")
NM = os.path.join(TOOLCHAIN, "bin", "fr30-elf-nm")
QEMU = os.environ.get("QEMU_FRN", "/home/memorai/qemu-frn/build/qemu-system-frn")
STOCK = os.environ.get("FW131", "/home/memorai/k10d-re/FWDC162B.BIN")
SF_SRC = os.path.join(ROOT, "gnu-compat", "runtime", "ieee754_softfloat.c")

START_S = r"""
    .section .text.start, "ax"
    .global _start
    .global halt_exit
    .global call_stock_cmpd
    .global call_stock_cmpf
_start:
    ldi:32 #0x82000000, r15
    ldi:32 #test_main, r0
    call @r0
halt_exit:
    bra halt_exit

call_stock_cmpd:
    st rp, @-r15
    ldi:32 #0x10544502, r0
    call @r0
    beq .L_eq
    bc  .L_lt
    ldi:8 #1, r4
    bra .L_ret
.L_eq:
    ldi:8 #0, r4
    bra .L_ret
.L_lt:
    ldi:8 #0xff, r4
    extsb r4
.L_ret:
    ld @r15+, rp
    ret

call_stock_cmpf:
    st rp, @-r15
    ldi:32 #0x10544534, r0
    call @r0
    beq .L_eq
    bc  .L_lt
    ldi:8 #1, r4
    bra .L_ret
"""

LINK_LD = r"""
SECTIONS {
    . = 0x81000000;
    .text : { *(.text.start) *(.text*) }
    .rodata : { *(.rodata*) }
    .data : { *(.data*) }
    .bss : { *(.bss*) *(COMMON) }
}
"""

HARNESS_C = r"""
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;

extern u64 soft_double_add(u32 hi_a, void *lo_a, u32 hi_b, u32 lo_b);
extern u64 soft_double_subtract(u32 hi_a, void *lo_a, u32 hi_b, u32 lo_b);
extern s64 soft_double_multiply(u32 hi_a, u32 lo_a, u32 hi_b, u32 lo_b);
extern s64 soft_double_divide(u32 hi_a, u32 lo_a, u32 hi_b, u32 lo_b);
extern int soft_double_compare4(u32 hi_a, u32 lo_a, u32 hi_b, u32 lo_b);
extern u64 soft_int_to_double(int s);
extern u32 soft_float_add(u32 a, u32 b);
extern u32 soft_float_subtract(u32 a, u32 b);
extern u32 soft_float_multiply(u32 a, u32 b);
extern u32 soft_float_divide(u32 a, u32 b);
extern u64 soft_float_compare(u32 a, u32 b);
extern u32 soft_double_to_float(u32 hi, u32 lo);
extern int soft_double_to_int(u32 hi, u32 lo);
extern u64 soft_float_to_double(u32 a);
extern int soft_float_to_int(u32 a);
extern u64 soft_uint_to_double(u32 u);
extern int soft_uint_to_float(u32 u);

typedef u64 (*fn_dd_d)(u32, u32, u32, u32);
typedef u32 (*fn_ff_f)(u32, u32);
typedef u32 (*fn_d_u)(u32, u32);
typedef int (*fn_d_i)(u32, u32);
typedef u64 (*fn_u_d)(u32);
typedef u32 (*fn_u_u)(u32);
typedef int (*fn_u_i)(u32);

#define STOCK_SUBD  ((fn_dd_d)0x1054421e)
#define STOCK_ADDD  ((fn_dd_d)0x10544224)
#define STOCK_SUBF  ((fn_ff_f)0x1054440c)
#define STOCK_ADDF  ((fn_ff_f)0x10544412)
#define STOCK_DIVD  ((fn_dd_d)0x105445a2)
#define STOCK_DIVF  ((fn_ff_f)0x105447aa)
#define STOCK_DTOF  ((fn_d_u)0x1054484c)
#define STOCK_DTOI  ((fn_d_i)0x105448ac)
#define STOCK_FTOD  ((fn_u_d)0x105448ea)
#define STOCK_FTOI  ((fn_u_i)0x10544912)
#define STOCK_ITOD  ((fn_u_d)0x1054494a)
#define STOCK_ITOF  ((fn_u_u)0x10544964)
#define STOCK_MULD  ((fn_dd_d)0x105449cc)
#define STOCK_MULF  ((fn_ff_f)0x10544ad0)
#define STOCK_UITOD ((fn_u_d)0x10544b8c)
#define STOCK_UITOF ((fn_u_u)0x10544bd6)

extern int call_stock_cmpd(u32 a_hi, u32 a_lo, u32 b_hi, u32 b_lo);
extern int call_stock_cmpf(u32 a, u32 b);

static u32 cand_itof(u32 param_1) {
    u32 uVar1 = (u32)((s32)param_1 >> 31);
    u32 uVar2 = uVar1 << 31;
    return ((u32)soft_uint_to_float((param_1 ^ uVar1) - uVar1)) | uVar2;
}

static void putc_uart(char c) { *(volatile unsigned char *)0x61 = (unsigned char)c; }
static void puts_uart(const char *s) { while (*s) putc_uart(*s++); }
static void puthex32(u32 v) {
    static const char hx[] = "0123456789abcdef";
    int i;
    for (i = 28; i >= 0; i -= 4) putc_uart(hx[(v >> i) & 0xf]);
}
static void puthex64(u64 v) { puthex32((u32)(v >> 32)); putc_uart('_'); puthex32((u32)v); }
static void putdec(u32 v) {
    char buf[12]; int n = 0;
    if (v == 0) { putc_uart('0'); return; }
    while (v) { buf[n++] = (char)('0' + (v % 10u)); v /= 10u; }
    while (n--) putc_uart(buf[n]);
}

static u32 rng = 0x12345678u;
static u32 next_u32(void) {
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return rng;
}
static void rand_norm_d(u32 *hi, u32 *lo) {
    u32 s = (next_u32() & 1u) << 31;
    u32 e = 0x3e0u + (next_u32() & 0x3fu);
    *hi = s | (e << 20) | (next_u32() & 0xfffffu);
    *lo = next_u32();
}
static u32 rand_norm_f(void) {
    u32 s = (next_u32() & 1u) << 31;
    u32 e = 0x60u + (next_u32() & 0x3fu);
    return s | (e << 23) | (next_u32() & 0x7fffffu);
}

static const u32 dvec[][2] = {
    {0x00000000u, 0x00000000u}, {0x80000000u, 0x00000000u},
    {0x3ff00000u, 0x00000000u}, {0xbff00000u, 0x00000000u},
    {0x3fe00000u, 0x00000000u}, {0xbfe00000u, 0x00000000u},
    {0x3ff80000u, 0x00000000u}, {0x40040000u, 0x00000000u},
    {0x40080000u, 0x00000000u}, {0x40840000u, 0x00000000u},
    {0x407e0000u, 0x00000000u}, {0x40ae4000u, 0x00000000u},
    {0x40a44000u, 0x00000000u}, {0x3ff00000u, 0x00000001u},
    {0x3ff00000u, 0x10000000u}, {0x3ff00000u, 0x30000000u},
    {0x00000000u, 0x00000001u}, {0x80000000u, 0x00000001u},
    {0x000fffffu, 0xffffffffu}, {0x00100000u, 0x00000000u},
    {0x380fffffu, 0xffffffffu}, {0x38100000u, 0x00000000u},
    {0x47efffffu, 0xe0000000u}, {0x47efffffu, 0xf0000000u},
    {0x41dfffffu, 0xffc00000u}, {0x41e00000u, 0x00000000u},
    {0x41e00000u, 0x00200000u}, {0x41efffffu, 0xffe00000u},
    {0x41f00000u, 0x00000000u}, {0xc1e00000u, 0x00000000u},
    {0xc1e00000u, 0x00200000u}, {0xc1f00000u, 0x00000000u},
    {0x7fefffffu, 0xffffffffu}, {0xffefffffu, 0xffffffffu},
    {0x7ff00000u, 0x00000000u}, {0xfff00000u, 0x00000000u},
    {0x7ff80000u, 0x00000000u}, {0xfff80000u, 0x00000000u},
    {0x7ff00000u, 0x00000001u}, {0x7ff81234u, 0x56789abcu},
};
#define NDVEC (sizeof(dvec)/sizeof(dvec[0]))

static const u32 fvec[] = {
    0x00000000u, 0x80000000u, 0x3f800000u, 0xbf800000u,
    0x3f000000u, 0xbf000000u, 0x3fc00000u, 0x40200000u,
    0x40400000u, 0x44200000u, 0x43f00000u, 0x45720000u,
    0x3f800001u, 0x00000001u, 0x80000001u, 0x00400000u,
    0x007fffffu, 0x00800000u, 0x4effffffu, 0x4f000000u,
    0x4f7fffffu, 0x4f800000u, 0xcf000000u, 0xcf800000u,
    0x7f7fffffu, 0xff7fffffu, 0x7f800000u, 0xff800000u,
    0x7fc00000u, 0xffc00000u, 0x7f800001u, 0x7fc12345u,
};
#define NFVEC (sizeof(fvec)/sizeof(fvec[0]))

static const u32 uvec[] = {
    0u, 1u, 2u, 3u, 7u, 15u, 16u, 255u, 256u, 480u, 640u, 2592u, 3872u,
    65535u, 65536u, 0x00ffffffu, 0x01000000u, 0x01000001u, 0x01000002u,
    0x01000003u, 0x7fffff7fu, 0x7fffff80u, 0x7fffff81u, 0x7fffffffu,
    0x80000000u, 0x80000001u, 0xffffff00u, 0xffffff7fu, 0xffffff80u, 0xffffffffu
};
#define NUVEC (sizeof(uvec)/sizeof(uvec[0]))

static u32 grand_bad = 0, grand_tot = 0;

static void report_d(const char *name, u32 ah, u32 al, u32 bh, u32 bl, u64 st, u64 ca, u32 *shown) {
    if (*shown < 4) {
        (*shown)++;
        puts_uart("  DIFF "); puts_uart(name); puts_uart(" a="); puthex32(ah); putc_uart('_'); puthex32(al);
        puts_uart(" b="); puthex32(bh); putc_uart('_'); puthex32(bl);
        puts_uart(" stock="); puthex64(st); puts_uart(" cand="); puthex64(ca); putc_uart('\n');
    }
}
static void report_f(const char *name, u32 a, u32 b, u32 st, u32 ca, u32 *shown) {
    if (*shown < 4) {
        (*shown)++;
        puts_uart("  DIFF "); puts_uart(name); puts_uart(" a="); puthex32(a);
        puts_uart(" b="); puthex32(b);
        puts_uart(" stock="); puthex32(st); puts_uart(" cand="); puthex32(ca); putc_uart('\n');
    }
}
static void report_summary(const char *name, u32 total, u32 bad) {
    grand_bad += bad; grand_tot += total;
    puts_uart("RESULT "); puts_uart(name); puts_uart(": "); putdec(bad); puts_uart(" / "); putdec(total); puts_uart(" mismatches\n");
}

void test_main(void) {
    u32 i, j, bad, tot, shown;

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NUVEC; i++) { u32 x = uvec[i]; u64 st = STOCK_UITOD(x), ca = soft_uint_to_double(x); tot++; if (st != ca) { bad++; report_d("__uitod", x, 0, 0, 0, st, ca, &shown); } }
    for (i = 0; i < 500; i++) { u32 x = next_u32(); u64 st = STOCK_UITOD(x), ca = soft_uint_to_double(x); tot++; if (st != ca) { bad++; report_d("__uitod", x, 0, 0, 0, st, ca, &shown); } }
    report_summary("__uitod", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NUVEC; i++) { u32 x = uvec[i]; u64 st = STOCK_ITOD(x), ca = soft_int_to_double((int)x); tot++; if (st != ca) { bad++; report_d("__itod", x, 0, 0, 0, st, ca, &shown); } }
    for (i = 0; i < 500; i++) { u32 x = next_u32(); u64 st = STOCK_ITOD(x), ca = soft_int_to_double((int)x); tot++; if (st != ca) { bad++; report_d("__itod", x, 0, 0, 0, st, ca, &shown); } }
    report_summary("__itod", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NUVEC; i++) { u32 x = uvec[i]; u32 st = STOCK_UITOF(x), ca = (u32)soft_uint_to_float(x); tot++; if (st != ca) { bad++; report_f("__uitof", x, 0, st, ca, &shown); } }
    for (i = 0; i < 500; i++) { u32 x = next_u32(); u32 st = STOCK_UITOF(x), ca = (u32)soft_uint_to_float(x); tot++; if (st != ca) { bad++; report_f("__uitof", x, 0, st, ca, &shown); } }
    report_summary("__uitof", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NUVEC; i++) { u32 x = uvec[i]; u32 st = STOCK_ITOF(x), ca = cand_itof(x); tot++; if (st != ca) { bad++; report_f("__itof", x, 0, st, ca, &shown); } }
    for (i = 0; i < 500; i++) { u32 x = next_u32(); u32 st = STOCK_ITOF(x), ca = cand_itof(x); tot++; if (st != ca) { bad++; report_f("__itof", x, 0, st, ca, &shown); } }
    report_summary("__itof", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NDVEC; i++) { u32 ah = dvec[i][0], al = dvec[i][1]; u32 st = (u32)STOCK_DTOI(ah, al), ca = (u32)soft_double_to_int(ah, al); tot++; if (st != ca) { bad++; report_f("__dtoi", ah, al, st, ca, &shown); } }
    for (i = 0; i < 500; i++) { u32 ah = next_u32(), al = next_u32(); u32 st = (u32)STOCK_DTOI(ah, al), ca = (u32)soft_double_to_int(ah, al); tot++; if (st != ca) { bad++; report_f("__dtoi", ah, al, st, ca, &shown); } }
    report_summary("__dtoi", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NFVEC; i++) { u32 a = fvec[i]; u32 st = (u32)STOCK_FTOI(a), ca = (u32)soft_float_to_int(a); tot++; if (st != ca) { bad++; report_f("__ftoi", a, 0, st, ca, &shown); } }
    for (i = 0; i < 500; i++) { u32 a = next_u32(); u32 st = (u32)STOCK_FTOI(a), ca = (u32)soft_float_to_int(a); tot++; if (st != ca) { bad++; report_f("__ftoi", a, 0, st, ca, &shown); } }
    report_summary("__ftoi", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NDVEC; i++) { u32 ah = dvec[i][0], al = dvec[i][1]; u32 st = STOCK_DTOF(ah, al), ca = soft_double_to_float(ah, al); tot++; if (st != ca) { bad++; report_f("__dtof", ah, al, st, ca, &shown); } }
    for (i = 0; i < 500; i++) { u32 ah = next_u32(), al = next_u32(); u32 st = STOCK_DTOF(ah, al), ca = soft_double_to_float(ah, al); tot++; if (st != ca) { bad++; report_f("__dtof", ah, al, st, ca, &shown); } }
    report_summary("__dtof", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NFVEC; i++) { u32 a = fvec[i]; u64 st = STOCK_FTOD(a), ca = soft_float_to_double(a); tot++; if (st != ca) { bad++; report_d("__ftod", a, 0, 0, 0, st, ca, &shown); } }
    for (i = 0; i < 500; i++) { u32 a = next_u32(); u64 st = STOCK_FTOD(a), ca = soft_float_to_double(a); tot++; if (st != ca) { bad++; report_d("__ftod", a, 0, 0, 0, st, ca, &shown); } }
    report_summary("__ftod", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NDVEC; i++) for (j = 0; j < NDVEC; j++) { u32 ah=dvec[i][0], al=dvec[i][1], bh=dvec[j][0], bl=dvec[j][1]; u64 st=STOCK_ADDD(ah,al,bh,bl), ca=soft_double_add(ah,(void*)al,bh,bl); tot++; if(st!=ca){bad++; report_d("__addd",ah,al,bh,bl,st,ca,&shown);} }
    for (i = 0; i < 500; i++) { u32 ah,al,bh,bl; rand_norm_d(&ah,&al); rand_norm_d(&bh,&bl); u64 st=STOCK_ADDD(ah,al,bh,bl), ca=soft_double_add(ah,(void*)al,bh,bl); tot++; if(st!=ca){bad++; report_d("__addd",ah,al,bh,bl,st,ca,&shown);} }
    report_summary("__addd", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NDVEC; i++) for (j = 0; j < NDVEC; j++) { u32 ah=dvec[i][0], al=dvec[i][1], bh=dvec[j][0], bl=dvec[j][1]; u64 st=STOCK_SUBD(ah,al,bh,bl), ca=soft_double_subtract(ah,(void*)al,bh,bl); tot++; if(st!=ca){bad++; report_d("__subd",ah,al,bh,bl,st,ca,&shown);} }
    for (i = 0; i < 500; i++) { u32 ah,al,bh,bl; rand_norm_d(&ah,&al); rand_norm_d(&bh,&bl); u64 st=STOCK_SUBD(ah,al,bh,bl), ca=soft_double_subtract(ah,(void*)al,bh,bl); tot++; if(st!=ca){bad++; report_d("__subd",ah,al,bh,bl,st,ca,&shown);} }
    report_summary("__subd", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NDVEC; i++) for (j = 0; j < NDVEC; j++) { u32 ah=dvec[i][0], al=dvec[i][1], bh=dvec[j][0], bl=dvec[j][1]; u64 st=STOCK_MULD(ah,al,bh,bl), ca=(u64)soft_double_multiply(ah,al,bh,bl); tot++; if(st!=ca){bad++; report_d("__muld",ah,al,bh,bl,st,ca,&shown);} }
    for (i = 0; i < 500; i++) { u32 ah,al,bh,bl; rand_norm_d(&ah,&al); rand_norm_d(&bh,&bl); u64 st=STOCK_MULD(ah,al,bh,bl), ca=(u64)soft_double_multiply(ah,al,bh,bl); tot++; if(st!=ca){bad++; report_d("__muld",ah,al,bh,bl,st,ca,&shown);} }
    report_summary("__muld", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NDVEC; i++) for (j = 0; j < NDVEC; j++) { u32 ah=dvec[i][0], al=dvec[i][1], bh=dvec[j][0], bl=dvec[j][1]; u64 st=STOCK_DIVD(ah,al,bh,bl), ca=(u64)soft_double_divide(ah,al,bh,bl); tot++; if(st!=ca){bad++; report_d("__divd",ah,al,bh,bl,st,ca,&shown);} }
    for (i = 0; i < 500; i++) { u32 ah,al,bh,bl; rand_norm_d(&ah,&al); rand_norm_d(&bh,&bl); u64 st=STOCK_DIVD(ah,al,bh,bl), ca=(u64)soft_double_divide(ah,al,bh,bl); tot++; if(st!=ca){bad++; report_d("__divd",ah,al,bh,bl,st,ca,&shown);} }
    report_summary("__divd", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NFVEC; i++) for (j = 0; j < NFVEC; j++) { u32 a=fvec[i], b=fvec[j]; u32 st=STOCK_ADDF(a,b), ca=soft_float_add(a,b); tot++; if(st!=ca){bad++; report_f("__addf",a,b,st,ca,&shown);} }
    for (i = 0; i < 500; i++) { u32 a=rand_norm_f(), b=rand_norm_f(); u32 st=STOCK_ADDF(a,b), ca=soft_float_add(a,b); tot++; if(st!=ca){bad++; report_f("__addf",a,b,st,ca,&shown);} }
    report_summary("__addf", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NFVEC; i++) for (j = 0; j < NFVEC; j++) { u32 a=fvec[i], b=fvec[j]; u32 st=STOCK_SUBF(a,b), ca=soft_float_subtract(a,b); tot++; if(st!=ca){bad++; report_f("__subf",a,b,st,ca,&shown);} }
    for (i = 0; i < 500; i++) { u32 a=rand_norm_f(), b=rand_norm_f(); u32 st=STOCK_SUBF(a,b), ca=soft_float_subtract(a,b); tot++; if(st!=ca){bad++; report_f("__subf",a,b,st,ca,&shown);} }
    report_summary("__subf", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NFVEC; i++) for (j = 0; j < NFVEC; j++) { u32 a=fvec[i], b=fvec[j]; u32 st=STOCK_MULF(a,b), ca=soft_float_multiply(a,b); tot++; if(st!=ca){bad++; report_f("__mulf",a,b,st,ca,&shown);} }
    for (i = 0; i < 500; i++) { u32 a=rand_norm_f(), b=rand_norm_f(); u32 st=STOCK_MULF(a,b), ca=soft_float_multiply(a,b); tot++; if(st!=ca){bad++; report_f("__mulf",a,b,st,ca,&shown);} }
    report_summary("__mulf", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NFVEC; i++) for (j = 0; j < NFVEC; j++) { u32 a=fvec[i], b=fvec[j]; u32 st=STOCK_DIVF(a,b), ca=soft_float_divide(a,b); tot++; if(st!=ca){bad++; report_f("__divf",a,b,st,ca,&shown);} }
    for (i = 0; i < 500; i++) { u32 a=rand_norm_f(), b=rand_norm_f(); u32 st=STOCK_DIVF(a,b), ca=soft_float_divide(a,b); tot++; if(st!=ca){bad++; report_f("__divf",a,b,st,ca,&shown);} }
    report_summary("__divf", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NDVEC; i++) for (j = 0; j < NDVEC; j++) { u32 ah=dvec[i][0], al=dvec[i][1], bh=dvec[j][0], bl=dvec[j][1]; int st=call_stock_cmpd(ah,al,bh,bl), ca=soft_double_compare4(ah,al,bh,bl); tot++; if(st!=ca){bad++; report_f("__cmpd",ah,bh,(u32)st,(u32)ca,&shown);} }
    report_summary("__cmpd", tot, bad);

    bad = 0; tot = 0; shown = 0;
    for (i = 0; i < NFVEC; i++) for (j = 0; j < NFVEC; j++) { u32 a=fvec[i], b=fvec[j]; int st=call_stock_cmpf(a,b), ca=(int)(s32)soft_float_compare(a,b); tot++; if(st!=ca){bad++; report_f("__cmpf",a,b,(u32)st,(u32)ca,&shown);} }
    report_summary("__cmpf", tot, bad);

    puts_uart("TOTAL: "); putdec(grand_bad); puts_uart(" / "); putdec(grand_tot); puts_uart(" mismatches\n");
}
"""


def main():
    tmp = tempfile.mkdtemp(prefix="lib911_vs_stock_", dir="/dev/shm")
    try:
        open(f"{tmp}/start.S", "w").write(START_S)
        open(f"{tmp}/link.ld", "w").write(LINK_LD)
        open(f"{tmp}/harness.c", "w").write(HARNESS_C)
        env = dict(os.environ, TMPDIR="/dev/shm")
        subprocess.run([GCC, "-c", f"{tmp}/start.S", "-o", f"{tmp}/start.o"], env=env, check=True)
        subprocess.run([GCC, "-Os", "-std=gnu89", "-ffreestanding", "-c",
                        f"{tmp}/harness.c", "-o", f"{tmp}/harness.o"], env=env, check=True)
        subprocess.run([GCC, "-Os", "-std=gnu89", "-ffreestanding", "-c",
                        f"-I{ROOT}/gnu-compat/include",
                        f"-I{ROOT}/gnu-compat",
                        f"-I{ROOT}/cpu/include",
                        "-include", f"{ROOT}/gnu-compat/runtime_decls.h",
                        SF_SRC, "-o", f"{tmp}/sf.o"], env=env, check=True)
        subprocess.run([GCC, "-nostdlib", "-nostartfiles", "-T", f"{tmp}/link.ld",
                        f"{tmp}/start.o", f"{tmp}/harness.o", f"{tmp}/sf.o",
                        "-o", f"{tmp}/harness.elf"], env=env, check=True)
        subprocess.run([OBJCOPY, "-O", "binary", f"{tmp}/harness.elf", f"{tmp}/harness.bin"],
                       env=env, check=True)
        syms = {l.split()[2]: l.split()[0]
                for l in subprocess.check_output([NM, f"{tmp}/harness.elf"], text=True).splitlines()
                if len(l.split()) >= 3}
        qenv = dict(env, FRN_COMPANION="0", FRN_ENTRY=f"0x{syms['_start']}", FRN_EXIT_PC=f"0x{syms['halt_exit']}")
        r = subprocess.run([QEMU, "-M", "k10d", "-bios", STOCK,
                            "-device", f"loader,file={tmp}/harness.bin,addr=0x81000000",
                            "-display", "none"], env=qenv, capture_output=True, text=True, timeout=60)
        total_line = None
        for l in r.stderr.splitlines():
            if l.startswith(("RESULT ", "  DIFF ", "TOTAL:")):
                print(l)
                if l.startswith("TOTAL:"):
                    total_line = l
        if r.returncode != 0 or not total_line or not total_line.startswith("TOTAL: 0 /"):
            print("FAIL: lib911 vs stock validation failed!", file=sys.stderr)
            sys.exit(1)
        print("PASS: all 18 lib911 routines match stock bit-for-bit.")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    main()
