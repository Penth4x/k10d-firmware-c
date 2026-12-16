#include "frv_intrinsics.h"
#include "../runtime_decls.h"

/* Clean, pure-u32 (zero libcalls on FR30) soft-float implementation matching
 * stock Fujitsu FR lib911 (0x1054421e..0x10544bd6) bit-for-bit, including:
 *   - Round-to-nearest-even (IEEE-754) on normal results
 *   - Flush-to-zero (FTZ) for denormal inputs and underflowing outputs
 *   - Canonical NaN: 0xffffffff_ffffffff (double) / 0xffffffff (float)
 *   - __dtoi/__ftoi: 32-bit magnitude for exp in [0..31], saturation for exp >= 32
 *   - __dtof/__ftod: exact stock NaN payload & denormal bit handling
 *   - __cmpd/__cmpf: exact stock FTZ & bit-order semantics
 */

typedef uint32_t u32;
typedef int32_t  s32;
typedef uint64_t u64;
typedef int64_t  s64;

static u64 pack64(u32 hi, u32 lo) {
    return ((u64)hi << 32) | (u64)lo;
}

/* 32x32 -> 64 unsigned multiply using only 16x16->32 multiplies (zero libcalls on FR30) */
static void umul32x32(u32 a, u32 b, u32 *hi_out, u32 *lo_out) {
    u32 a0 = a & 0xffffu, a1 = a >> 16;
    u32 b0 = b & 0xffffu, b1 = b >> 16;
    u32 p0 = a0 * b0;
    u32 p1 = a0 * b1;
    u32 p2 = a1 * b0;
    u32 p3 = a1 * b1;
    u32 mid = (p0 >> 16) + (p1 & 0xffffu) + (p2 & 0xffffu);
    *lo_out = (p0 & 0xffffu) | (mid << 16);
    *hi_out = p3 + (p1 >> 16) + (p2 >> 16) + (mid >> 16);
}

static void add64(u32 ah, u32 al, u32 bh, u32 bl, u32 *rh, u32 *rl) {
    u32 lo = al + bl;
    u32 cy = (lo < al) ? 1u : 0u;
    *rl = lo;
    *rh = ah + bh + cy;
}

static void sub64(u32 ah, u32 al, u32 bh, u32 bl, u32 *rh, u32 *rl) {
    u32 lo = al - bl;
    u32 bw = (al < bl) ? 1u : 0u;
    *rl = lo;
    *rh = ah - bh - bw;
}

static void shr64_sticky(u32 hi, u32 lo, u32 n, u32 *rh, u32 *rl) {
    if (n == 0) { *rh = hi; *rl = lo; return; }
    if (n >= 64) { *rh = 0; *rl = (hi | lo) ? 1u : 0u; return; }
    if (n >= 32) {
        u32 k = n - 32;
        u32 st = (lo != 0) ? 1u : 0u;
        if (k > 0) {
            if (hi & ((1u << k) - 1u)) st = 1u;
            *rl = (hi >> k) | st;
        } else {
            *rl = hi | st;
        }
        *rh = 0;
        return;
    }
    u32 st = (lo & ((1u << n) - 1u)) ? 1u : 0u;
    *rl = (lo >> n) | (hi << (32 - n)) | st;
    *rh = hi >> n;
}

static void shl64(u32 hi, u32 lo, u32 n, u32 *rh, u32 *rl) {
    if (n == 0) { *rh = hi; *rl = lo; return; }
    if (n >= 32) { *rh = lo << (n - 32); *rl = 0; return; }
    *rh = (hi << n) | (lo >> (32 - n));
    *rl = lo << n;
}

static int clz32(u32 x) {
    int n = 0;
    if (x == 0) return 32;
    if ((x & 0xffff0000u) == 0) { n += 16; x <<= 16; }
    if ((x & 0xff000000u) == 0) { n += 8;  x <<= 8;  }
    if ((x & 0xf0000000u) == 0) { n += 4;  x <<= 4;  }
    if ((x & 0xc0000000u) == 0) { n += 2;  x <<= 2;  }
    if ((x & 0x80000000u) == 0) { n += 1; }
    return n;
}

/* Pack normalized double (stock lib911 FTZ: biased <= 0 flushes to signed zero) */
static u64 pack_double(u32 sign, s32 exp, u32 mh, u32 ml) {
    if ((mh | ml) == 0) return pack64(sign, 0);
    while (mh >= (1u << 24)) {
        u32 st = ml & 1u;
        ml = (ml >> 1) | (mh << 31) | st;
        mh >>= 1;
        exp++;
    }
    while (mh < (1u << 23)) {
        mh = (mh << 1) | (ml >> 31);
        ml <<= 1;
        exp--;
    }
    s32 biased = exp + 1023;
    if (biased <= 0) return pack64(sign, 0);
    u32 grs = ml & 7u;
    u32 lsb = (ml >> 3) & 1u;
    ml = (ml >> 3) | (mh << 29);
    mh >>= 3;
    if (grs > 4u || (grs == 4u && lsb)) {
        add64(mh, ml, 0, 1u, &mh, &ml);
        if (mh >= (1u << 21)) {
            ml = (ml >> 1) | (mh << 31);
            mh >>= 1;
            biased++;
        }
    }
    if (biased >= 0x7ff) {
        return pack64(sign | 0x7ff00000u, 0);
    }
    return pack64(sign | ((u32)biased << 20) | (mh & 0xfffffu), ml);
}

/* Pack normalized float (stock lib911 FTZ: biased <= 0 flushes to signed zero) */
static u32 pack_float(u32 sign, s32 exp, u32 m) {
    if (m == 0) return sign;
    while (m >= (1u << 27)) {
        u32 st = m & 1u;
        m = (m >> 1) | st;
        exp++;
    }
    while (m < (1u << 26)) {
        m <<= 1;
        exp--;
    }
    s32 biased = exp + 127;
    if (biased <= 0) return sign;
    u32 grs = m & 7u;
    u32 lsb = (m >> 3) & 1u;
    m >>= 3;
    if (grs > 4u || (grs == 4u && lsb)) {
        m++;
        if (m >= (1u << 24)) {
            m >>= 1;
            biased++;
        }
    }
    if (biased >= 0xff) return sign | 0x7f800000u;
    return sign | ((u32)biased << 23) | (m & 0x7fffffu);
}

u64 soft_uint_to_double(u32 u) {
    if (u == 0) return 0;
    int lz = clz32(u);
    s32 exp = 31 - lz;
    u32 norm = u << lz;
    u32 mh = (norm >> 11) & 0xfffffu;
    u32 ml = norm << 21;
    return pack64(((u32)(exp + 1023) << 20) | mh, ml);
}

u64 soft_int_to_double(s32 s) {
    if (s == 0) return 0;
    u32 sign = (s < 0) ? 0x80000000u : 0u;
    u32 mag = (s < 0) ? (u32)(0u - (u32)s) : (u32)s;
    return soft_uint_to_double(mag) | ((u64)sign << 32);
}

s32 soft_uint_to_float(u32 u) {
    if (u == 0) return 0;
    int lz = clz32(u);
    s32 exp = 31 - lz;
    u32 norm = u << lz;
    u32 st = (norm & 0x1fu) ? 1u : 0u;
    u32 m = (norm >> 5) | st;
    return (s32)pack_float(0, exp, m);
}

u64 soft_double_add_core(u32 ah, u32 al, u32 bh, u32 bl) {
    /* Match stock __addd (0x10544224): order operands so |a| >= |b| first */
    u32 am = ah << 1, bm = bh << 1;
    if (am < bm || (am == bm && al < bl)) {
        u32 t;
        t = ah; ah = bh; bh = t;
        t = al; al = bl; bl = t;
    }
    u32 sa = ah & 0x80000000u, sb = bh & 0x80000000u;
    s32 ea = (s32)((ah >> 20) & 0x7ffu), eb = (s32)((bh >> 20) & 0x7ffu);
    u32 mah = ah & 0xfffffu, mal = al;
    u32 mbh = bh & 0xfffffu, mbl = bl;

    if (ea == 0) return pack64(sa & sb, 0);
    if (ea == 0x7ff) {
        if ((mah | mal) != 0) return pack64(ah | 0x00080000u, al);
        if (eb == 0x7ff && ((mbh | mbl) != 0 || sa != sb)) return pack64(ah | 0x00080000u, al);
        return pack64(ah, al);
    }
    if (eb == 0) return pack64(ah, al);

    mah |= 0x100000u;
    mbh |= 0x100000u;
    shl64(mah, mal, 3, &mah, &mal);
    shl64(mbh, mbl, 3, &mbh, &mbl);
    u32 diff = (u32)(ea - eb);
    shr64_sticky(mbh, mbl, diff, &mbh, &mbl);

    u32 rh, rl;
    if (sa == sb) {
        add64(mah, mal, mbh, mbl, &rh, &rl);
    } else {
        sub64(mah, mal, mbh, mbl, &rh, &rl);
        if ((rh | rl) == 0) return 0;
    }
    return pack_double(sa, ea - 1023, rh, rl);
}

ulonglong soft_double_add(uint ah, void *al_p, uint bh, uint bl) {
    return (ulonglong)soft_double_add_core(ah, (u32)(uintptr_t)al_p, bh, bl);
}

ulonglong soft_double_subtract(uint ah, void *al_p, uint bh, uint bl) {
    return (ulonglong)soft_double_add_core(ah, (u32)(uintptr_t)al_p, bh ^ 0x80000000u, bl);
}

s64 soft_double_multiply(u32 ah, u32 al, u32 bh, u32 bl) {
    u32 sign = (ah ^ bh) & 0x80000000u;
    s32 ea = (s32)((ah >> 20) & 0x7ffu), eb = (s32)((bh >> 20) & 0x7ffu);
    u32 mah = ah & 0xfffffu, mal = al;
    u32 mbh = bh & 0xfffffu, mbl = bl;

    if (ea == 0x7ff) {
        if ((mah | mal) != 0 || eb == 0 || (eb == 0x7ff && (mbh | mbl) != 0))
            return (s64)pack64(0xffffffffu, 0xffffffffu);
        return (s64)pack64(sign | 0x7ff00000u, 0);
    }
    if (eb == 0x7ff) {
        if ((mbh | mbl) != 0 || ea == 0)
            return (s64)pack64(0xffffffffu, 0xffffffffu);
        return (s64)pack64(sign | 0x7ff00000u, 0);
    }
    if (ea == 0 || eb == 0) return (s64)pack64(sign, 0);

    mah |= 0x100000u;
    mbh |= 0x100000u;

    /* 53x53 -> 106 bit product */
    u32 hh_h, hh_l, hl_h, hl_l, lh_h, lh_l, ll_h, ll_l;
    umul32x32(mah, mbh, &hh_h, &hh_l);
    umul32x32(mah, mbl, &hl_h, &hl_l);
    umul32x32(mal, mbh, &lh_h, &lh_l);
    umul32x32(mal, mbl, &ll_h, &ll_l);

    u32 c1 = 0, c2 = 0, w0, w1, w2, w3;
    w0 = ll_l;
    w1 = ll_h;
    { u32 t = w1 + hl_l; if (t < w1) c1++; w1 = t; }
    { u32 t = w1 + lh_l; if (t < w1) c1++; w1 = t; }
    w2 = hh_l + c1; if (w2 < hh_l) c2++;
    { u32 t = w2 + hl_h; if (t < w2) c2++; w2 = t; }
    { u32 t = w2 + lh_h; if (t < w2) c2++; w2 = t; }
    w3 = hh_h + c2;

    u32 rh = (w3 << 15) | (w2 >> 17);
    u32 rl = (w2 << 15) | (w1 >> 17);
    if ((w1 & 0x1ffffu) || w0) rl |= 1u;

    return (s64)pack_double(sign, (ea - 1023) + (eb - 1023), rh, rl);
}

s64 soft_double_divide(u32 ah, u32 al, u32 bh, u32 bl) {
    u32 sign = (ah ^ bh) & 0x80000000u;
    s32 ea = (s32)((ah >> 20) & 0x7ffu), eb = (s32)((bh >> 20) & 0x7ffu);
    u32 mah = ah & 0xfffffu, mal = al;
    u32 mbh = bh & 0xfffffu, mbl = bl;

    if (ea == 0x7ff) {
        if ((mah | mal) != 0 || eb == 0x7ff) return (s64)pack64(0xffffffffu, 0xffffffffu);
        return (s64)pack64(sign | 0x7ff00000u, 0);
    }
    if (eb == 0x7ff) {
        if ((mbh | mbl) != 0) return (s64)pack64(0xffffffffu, 0xffffffffu);
        return (s64)pack64(sign, 0);
    }
    if (eb == 0) {
        if (ea == 0) return (s64)pack64(0xffffffffu, 0xffffffffu);
        return (s64)pack64(sign | 0x7ff00000u, 0);
    }
    if (ea == 0) return (s64)pack64(sign, 0);

    mah |= 0x100000u;
    mbh |= 0x100000u;

    s32 exp = (ea - 1023) - (eb - 1023);
    if (mah < mbh || (mah == mbh && mal < mbl)) {
        mah = (mah << 1) | (mal >> 31);
        mal <<= 1;
        exp--;
    }
    u32 qh = 0, ql = 0;
    int i;
    for (i = 0; i < 55; i++) {
        qh = (qh << 1) | (ql >> 31);
        ql <<= 1;
        if (mah > mbh || (mah == mbh && mal >= mbl)) {
            sub64(mah, mal, mbh, mbl, &mah, &mal);
            ql |= 1u;
        }
        mah = (mah << 1) | (mal >> 31);
        mal <<= 1;
    }
    qh = (qh << 1) | (ql >> 31);
    ql = (ql << 1) | ((mah | mal) ? 1u : 0u);
    return (s64)pack_double(sign, exp, qh, ql);
}

int soft_double_compare4(uint ah, uint al, uint bh, uint bl) {
    u32 ea = (ah >> 20) & 0x7ffu, eb = (bh >> 20) & 0x7ffu;
    u32 mh_a = ah << 1, mh_b = bh << 1;
    int sa = (int)(ah >> 31), sb = (int)(bh >> 31);
    if (eb == 0) return (ea == 0) ? 0 : (sa ? -1 : 1);
    if (sb) {
        if (!sa) return 1;
        if (mh_b != mh_a) return (mh_b < mh_a) ? -1 : 1;
        return (bl != al) ? (bl < al ? -1 : 1) : 0;
    }
    if (sa || ea == 0) return -1;
    if (mh_a != mh_b) return (mh_a < mh_b) ? -1 : 1;
    return (al != bl) ? (al < bl ? -1 : 1) : 0;
}

s32 soft_double_to_int(u32 ah, u32 al) {
    s32 exp = (s32)((ah >> 20) & 0x7ffu) - 1023;
    if (exp < 0) return 0;
    if (exp >= 32) return (ah & 0x80000000u) ? (s32)0x80000000u : 0x7fffffff;
    u32 mant = ((ah & 0xfffffu) << 11) | (al >> 21) | 0x80000000u;
    u32 val = mant >> (31 - exp);
    return (ah & 0x80000000u) ? (s32)(0u - val) : (s32)val;
}

u32 soft_double_to_float(u32 ah, u32 al) {
    u32 sign = ah & 0x80000000u;
    u32 mag = ah & 0x7fffffffu;
    s32 ea = (s32)(mag >> 20);
    if (ea == 0x7ff) {
        u32 r = ((mag << 4) >> 1) | (al >> 29);
        if (al << 3) r |= 1u;
        return sign | r;
    }
    /* Match stock __dtof (0x10544870): round to nearest-even FIRST, then bias-adjust and FTZ */
    if (al & 0x10000000u) {
        u32 add = ((al << 4) != 0) ? 0x20000000u : (al & 0x20000000u);
        u32 nlo = al + add;
        if (nlo < al) mag++;
        al = nlo;
    }
    if (mag < 0x38100000u) return sign;
    mag -= 0x38000000u;
    if (mag >= 0x0ff00000u) return sign | 0x7f800000u;
    return sign | (mag << 3) | (al >> 29);
}

u64 soft_float_to_double(u32 a) {
    u32 sign = a & 0x80000000u;
    u32 ea = (a >> 23) & 0xffu;
    if (ea == 0 || ea == 0xffu) {
        u32 mag = a << 1;
        u32 mh = ((u32)((s32)mag >> 3)) >> 1;
        return pack64(sign | mh, a << 29);
    }
    u32 ma = a & 0x7fffffu;
    u32 mh = (ma >> 3) & 0xfffffu;
    u32 ml = ma << 29;
    return pack64(sign | ((ea - 127u + 1023u) << 20) | mh, ml);
}

s32 soft_float_to_int(u32 a) {
    s32 exp = (s32)((a >> 23) & 0xffu) - 127;
    if (exp < 0) return 0;
    if (exp >= 32) return (a & 0x80000000u) ? (s32)0x80000000u : 0x7fffffff;
    u32 mant = ((a & 0x7fffffu) << 8) | 0x80000000u;
    u32 val = mant >> (31 - exp);
    return (a & 0x80000000u) ? (s32)(0u - val) : (s32)val;
}

static u32 soft_float_add_core(u32 a, u32 b) {
    u32 sa = a & 0x80000000u, sb = b & 0x80000000u;
    s32 ea = (s32)((a >> 23) & 0xffu), eb = (s32)((b >> 23) & 0xffu);
    u32 ma = a & 0x7fffffu, mb = b & 0x7fffffu;
    if (ea == 0xff) {
        if (ma) return 0xffffffffu;
        if (eb == 0xff && (mb || sa != sb)) return 0xffffffffu;
        return a;
    }
    if (eb == 0xff) return mb ? 0xffffffffu : b;
    if (ea == 0) {
        if (eb == 0) return sa & sb;
        return b;
    }
    if (eb == 0) return a;
    ma |= 0x800000u;
    mb |= 0x800000u;
    ma <<= 3; mb <<= 3;
    if (ea < eb || (ea == eb && ma < mb)) {
        u32 t; s32 te;
        t = sa; sa = sb; sb = t;
        te = ea; ea = eb; eb = te;
        t = ma; ma = mb; mb = t;
    }
    u32 diff = (u32)(ea - eb);
    if (diff >= 32) mb = (mb != 0) ? 1u : 0u;
    else if (diff > 0) {
        u32 st = (mb & ((1u << diff) - 1u)) ? 1u : 0u;
        mb = (mb >> diff) | st;
    }
    u32 r = (sa == sb) ? (ma + mb) : (ma - mb);
    if (r == 0) return 0;
    return pack_float(sa, ea - 127, r);
}

u32 soft_float_add(u32 a, u32 b) { return soft_float_add_core(a, b); }
u32 soft_float_subtract(u32 a, u32 b) { return soft_float_add_core(a, b ^ 0x80000000u); }

uint soft_float_multiply(uint a, uint b) {
    u32 sign = (a ^ b) & 0x80000000u;
    s32 ea = (s32)((a >> 23) & 0xffu), eb = (s32)((b >> 23) & 0xffu);
    u32 ma = a & 0x7fffffu, mb = b & 0x7fffffu;
    if (ea == 0xff) {
        if (ma || eb == 0 || (eb == 0xff && mb)) return 0xffffffffu;
        return sign | 0x7f800000u;
    }
    if (eb == 0xff) {
        if (mb || ea == 0) return 0xffffffffu;
        return sign | 0x7f800000u;
    }
    if (ea == 0 || eb == 0) return sign;
    ma |= 0x800000u;
    mb |= 0x800000u;
    u32 ph, pl;
    umul32x32(ma << 8, mb << 8, &ph, &pl);
    u32 st = ((ph & 0xfu) | pl) ? 1u : 0u;
    return pack_float(sign, (ea - 127) + (eb - 127), (ph >> 4) | st);
}

u32 soft_float_divide(u32 a, u32 b) {
    u32 sign = (a ^ b) & 0x80000000u;
    s32 ea = (s32)((a >> 23) & 0xffu), eb = (s32)((b >> 23) & 0xffu);
    u32 ma = a & 0x7fffffu, mb = b & 0x7fffffu;
    if (ea == 0xff) {
        if (ma || eb == 0xff) return 0xffffffffu;
        return sign | 0x7f800000u;
    }
    if (eb == 0xff) return mb ? 0xffffffffu : sign;
    if (eb == 0) return (ea == 0) ? 0xffffffffu : (sign | 0x7f800000u);
    if (ea == 0) return sign;
    ma |= 0x800000u;
    mb |= 0x800000u;
    s32 exp = (ea - 127) - (eb - 127);
    if (ma < mb) { ma <<= 1; exp--; }
    u32 q = 0;
    int i;
    for (i = 0; i < 26; i++) {
        q <<= 1;
        if (ma >= mb) { ma -= mb; q |= 1u; }
        ma <<= 1;
    }
    q = (q << 1) | (ma ? 1u : 0u);
    return pack_float(sign, exp, q);
}

int soft_double_compare(uint ah, void *al_p, uint bh) {
    return soft_double_compare4(ah, (u32)(uintptr_t)al_p, bh, 0u);
}

ulonglong soft_float_compare(uint a, uint b) {
    u32 ea = (a >> 23) & 0xffu, eb = (b >> 23) & 0xffu;
    u32 ma = a << 1, mb = b << 1;
    int sa = (int)(a >> 31), sb = (int)(b >> 31);
    int cmp;
    if (eb == 0) cmp = (ea == 0) ? 0 : (sa ? -1 : 1);
    else if (sb) cmp = !sa ? 1 : ((mb < ma) ? -1 : (mb == ma ? 0 : 1));
    else if (sa || ma == 0) cmp = -1;
    else cmp = (ma < mb) ? -1 : (ma == mb ? 0 : 1);
    return (ulonglong)(u32)cmp;
}
