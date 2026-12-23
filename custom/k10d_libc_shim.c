/* Minimal freestanding libc + libm shim for PUC Lua 5.4 (LUA_32BITS) on Pentax K10D (FR30).
 * Self-contained: links cleanly with K10D firmware without requiring newlib.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <limits.h>
#include <float.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <time.h>

__attribute__((weak)) int errno = 0;

static struct lconv k10d_lconv;
struct lconv *localeconv(void) {
    k10d_lconv.decimal_point = ".";
    return &k10d_lconv;
}
char *setlocale(int category, const char *locale) {
    (void)category; (void)locale;
    return "C";
}

/* ---- ctype ---- */
int isspace(int c) { return c == ' ' || (c >= '\t' && c <= '\r'); }
int isdigit(int c) { return c >= '0' && c <= '9'; }
int isxdigit(int c) { return isdigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); }
int islower(int c) { return c >= 'a' && c <= 'z'; }
int isupper(int c) { return c >= 'A' && c <= 'Z'; }
int isalpha(int c) { return islower(c) || isupper(c); }
int isalnum(int c) { return isalpha(c) || isdigit(c); }
int iscntrl(int c) { return (c >= 0 && c < 0x20) || c == 0x7f; }
int isgraph(int c) { return c > 0x20 && c < 0x7f; }
int isprint(int c) { return c >= 0x20 && c < 0x7f; }
int ispunct(int c) { return isgraph(c) && !isalnum(c); }
int tolower(int c) { return isupper(c) ? c + ('a' - 'A') : c; }
int toupper(int c) { return islower(c) ? c - ('a' - 'A') : c; }

/* ---- string/mem helpers (prefixed/weak so K10D's own memcpy/memset/strlen win when linked) ---- */
__attribute__((weak)) void *memcpy(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    while (n--) *d++ = *s++;
    return dst;
}
__attribute__((weak)) void *memmove(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    if (d < s) {
        while (n--) *d++ = *s++;
    } else if (d > s) {
        d += n; s += n;
        while (n--) *--d = *--s;
    }
    return dst;
}
__attribute__((weak)) void *memset(void *dst, int c, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    while (n--) *d++ = (unsigned char)c;
    return dst;
}
__attribute__((weak)) int memcmp(const void *a, const void *b, size_t n) {
    const unsigned char *pa = (const unsigned char *)a;
    const unsigned char *pb = (const unsigned char *)b;
    while (n--) {
        if (*pa != *pb) return (int)*pa - (int)*pb;
        pa++; pb++;
    }
    return 0;
}
void *memchr(const void *s, int c, size_t n) {
    const unsigned char *p = (const unsigned char *)s;
    unsigned char uc = (unsigned char)c;
    while (n--) {
        if (*p == uc) return (void *)p;
        p++;
    }
    return NULL;
}
__attribute__((weak)) size_t strlen(const char *s) {
    const char *p = s;
    while (*p) p++;
    return (size_t)(p - s);
}
__attribute__((weak)) int strcmp(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}
__attribute__((weak)) int strncmp(const char *a, const char *b, size_t n) {
    while (n && *a && *a == *b) { a++; b++; n--; }
    return n ? ((int)(unsigned char)*a - (int)(unsigned char)*b) : 0;
}
int strcoll(const char *a, const char *b) { return strcmp(a, b); }
__attribute__((weak)) char *strcpy(char *d, const char *s) {
    char *r = d;
    while ((*d++ = *s++) != 0) {}
    return r;
}
__attribute__((weak)) char *strncpy(char *d, const char *s, size_t n) {
    char *r = d;
    while (n && *s) { *d++ = *s++; n--; }
    while (n--) *d++ = '\0';
    return r;
}
__attribute__((weak)) char *strcat(char *d, const char *s) {
    char *r = d;
    while (*d) d++;
    while ((*d++ = *s++) != 0) {}
    return r;
}
__attribute__((weak)) char *strncat(char *d, const char *s, size_t n) {
    char *r = d;
    while (*d) d++;
    while (n-- && *s) *d++ = *s++;
    *d = '\0';
    return r;
}
char *strchr(const char *s, int c) {
    char ch = (char)c;
    for (;;) {
        if (*s == ch) return (char *)s;
        if (!*s) return NULL;
        s++;
    }
}
__attribute__((weak)) char *strstr(const char *hay, const char *ndl) {
    size_t nl = strlen(ndl);
    if (nl == 0) return (char *)hay;
    for (; *hay; hay++) {
        if (*hay == *ndl && strncmp(hay, ndl, nl) == 0) return (char *)hay;
    }
    return NULL;
}
char *strpbrk(const char *s, const char *accept) {
    for (; *s; s++) {
        if (strchr(accept, (unsigned char)*s)) return (char *)s;
    }
    return NULL;
}
size_t strspn(const char *s, const char *accept) {
    size_t n = 0;
    while (*s && strchr(accept, (unsigned char)*s)) { s++; n++; }
    return n;
}
char *strerror(int errnum) {
    (void)errnum;
    return "error";
}

/* ---- numeric conversions ---- */
__attribute__((weak)) long strtol(const char *nptr, char **endptr, int base) {
    const char *s = nptr;
    int neg = 0;
    unsigned long acc = 0;
    while (isspace((unsigned char)*s)) s++;
    if (*s == '-') { neg = 1; s++; }
    else if (*s == '+') { s++; }
    if (base == 0) {
        if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) { base = 16; s += 2; }
        else if (s[0] == '0') { base = 8; s++; }
        else { base = 10; }
    } else if (base == 16 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        s += 2;
    }
    const char *start = s;
    for (; *s; s++) {
        int d;
        if (*s >= '0' && *s <= '9') d = *s - '0';
        else if (*s >= 'a' && *s <= 'z') d = *s - 'a' + 10;
        else if (*s >= 'A' && *s <= 'Z') d = *s - 'A' + 10;
        else break;
        if (d >= base) break;
        acc = acc * (unsigned long)base + (unsigned long)d;
    }
    if (endptr) *endptr = (char *)(s == start ? nptr : s);
    return neg ? -(long)acc : (long)acc;
}

float strtof(const char *nptr, char **endptr) {
    const char *s = nptr;
    int neg = 0;
    while (isspace((unsigned char)*s)) s++;
    if (*s == '-') { neg = 1; s++; }
    else if (*s == '+') { s++; }
    const char *start = s;
    double val = 0.0;
    int any = 0;
    while (isdigit((unsigned char)*s)) {
        val = val * 10.0 + (*s - '0');
        s++; any = 1;
    }
    if (*s == '.') {
        s++;
        double frac = 0.1;
        while (isdigit((unsigned char)*s)) {
            val += (*s - '0') * frac;
            frac *= 0.1;
            s++; any = 1;
        }
    }
    if (any && (*s == 'e' || *s == 'E')) {
        const char *es = s + 1;
        int eneg = 0;
        if (*es == '-') { eneg = 1; es++; }
        else if (*es == '+') { es++; }
        if (isdigit((unsigned char)*es)) {
            int exp = 0;
            while (isdigit((unsigned char)*es)) { exp = exp * 10 + (*es - '0'); es++; }
            double p = 1.0;
            while (exp > 0) { p *= 10.0; exp--; }
            val = eneg ? (val / p) : (val * p);
            s = es;
        }
    }
    if (!any) {
        if (endptr) *endptr = (char *)nptr;
        return 0.0f;
    }
    if (endptr) *endptr = (char *)s;
    return (float)(neg ? -val : val);
}
double strtod(const char *nptr, char **endptr) { return (double)strtof(nptr, endptr); }
int abs(int x) { return x < 0 ? -x : x; }

/* ---- FR30 libgcc single-precision IEEE-754 soft-float + 64-bit int div/mod ----
 * gnu-compat/softfloat_bridge.c bridges double (df) helpers only; Lua 5.4 (LUA_32BITS)
 * and LVGL emit single-precision (sf) and 64-bit div/mod libgcc calls. Bridge them to
 * the stock-verified gnu-compat/runtime/ieee754_softfloat.c implementations so ZERO
 * runtime helpers are ever stubbed! */
extern uint32_t soft_float_add(uint32_t a, uint32_t b);
extern uint32_t soft_float_subtract(uint32_t a, uint32_t b);
extern uint32_t soft_float_multiply(uint32_t a, uint32_t b);
extern uint32_t soft_float_divide(uint32_t a, uint32_t b);
extern uint64_t soft_float_compare(uint32_t a, uint32_t b);
extern int32_t  soft_float_to_int(uint32_t a);
extern uint32_t soft_double_to_float(uint32_t ah, uint32_t al);
extern uint64_t soft_int_to_double(int32_t i);
extern uint64_t soft_uint_to_double(uint32_t u);
extern int32_t  soft_double_compare4(uint32_t ah, uint32_t al, uint32_t bh, uint32_t bl);

static inline uint32_t k10d_f32_bits(float f) { union { float f; uint32_t u; } x; x.f = f; return x.u; }
static inline float    k10d_f32_from(uint32_t u) { union { float f; uint32_t u; } x; x.u = u; return x.f; }
static inline uint64_t k10d_f64_bits(double d) { union { double d; uint64_t u; } x; x.d = d; return x.u; }
static inline int k10d_is_nan_f(uint32_t u) { return ((u >> 23) & 0xffu) == 0xffu && (u & 0x7fffffu) != 0u; }
static inline int k10d_is_nan_d(uint32_t h, uint32_t l) { return ((h >> 20) & 0x7ffu) == 0x7ffu && (((h & 0xfffffu) | l) != 0u); }

float __addsf3(float a, float b) { return k10d_f32_from(soft_float_add(k10d_f32_bits(a), k10d_f32_bits(b))); }
float __subsf3(float a, float b) { return k10d_f32_from(soft_float_subtract(k10d_f32_bits(a), k10d_f32_bits(b))); }
float __mulsf3(float a, float b) { return k10d_f32_from(soft_float_multiply(k10d_f32_bits(a), k10d_f32_bits(b))); }
float __divsf3(float a, float b) { return k10d_f32_from(soft_float_divide(k10d_f32_bits(a), k10d_f32_bits(b))); }
float __truncdfsf2(double a) {
    uint64_t u = k10d_f64_bits(a);
    return k10d_f32_from(soft_double_to_float((uint32_t)(u >> 32), (uint32_t)u));
}
int __fixsfsi(float a) { return (int)soft_float_to_int(k10d_f32_bits(a)); }
unsigned int __fixunssfsi(float a) {
    uint32_t u = k10d_f32_bits(a);
    if (u & 0x80000000u) return 0u;
    int32_t exp = (int32_t)((u >> 23) & 0xffu) - 127;
    if (exp < 0) return 0u;
    if (exp >= 32) return 0xffffffffu;
    uint32_t mant = ((u & 0x7fffffu) << 8) | 0x80000000u;
    return mant >> (31 - exp);
}
unsigned int __fixunsdfsi(double a) {
    uint64_t u = k10d_f64_bits(a);
    uint32_t ah = (uint32_t)(u >> 32), al = (uint32_t)u;
    if (ah & 0x80000000u) return 0u;
    int32_t exp = (int32_t)((ah >> 20) & 0x7ffu) - 1023;
    if (exp < 0) return 0u;
    if (exp >= 32) return 0xffffffffu;
    uint32_t mant = ((ah & 0xfffffu) << 11) | (al >> 21) | 0x80000000u;
    return mant >> (31 - exp);
}
float __floatsisf(int i) {
    uint64_t d = soft_int_to_double((int32_t)i);
    return k10d_f32_from(soft_double_to_float((uint32_t)(d >> 32), (uint32_t)d));
}
float __floatunsisf(unsigned int u) {
    uint64_t d = soft_uint_to_double((uint32_t)u);
    return k10d_f32_from(soft_double_to_float((uint32_t)(d >> 32), (uint32_t)d));
}
float __floatundisf(unsigned long long u) {
    if (u == 0ULL) return k10d_f32_from(0u);
    int msb = 63;
    while (msb > 0 && ((u >> msb) & 1ULL) == 0ULL) msb--;
    uint32_t exp = (uint32_t)(msb + 127);
    uint32_t mant;
    if (msb <= 23) {
        mant = ((uint32_t)(u << (23 - msb))) & 0x7fffffu;
    } else {
        int sh = msb - 23;
        uint32_t q = (uint32_t)(u >> sh);
        uint64_t rem = u & ((1ULL << sh) - 1ULL);
        uint64_t half = 1ULL << (sh - 1);
        if (rem > half || (rem == half && (q & 1u))) {
            q++;
            if (q == 0x1000000u) { q >>= 1; exp++; }
        }
        mant = q & 0x7fffffu;
    }
    return k10d_f32_from((exp << 23) | mant);
}
float __floatdisf(long long i) {
    if (i >= 0) return __floatundisf((unsigned long long)i);
    unsigned long long u = (unsigned long long)(-(i + 1LL)) + 1ULL;
    return k10d_f32_from(k10d_f32_bits(__floatundisf(u)) | 0x80000000u);
}

int __unordsf2(float a, float b) {
    return (k10d_is_nan_f(k10d_f32_bits(a)) || k10d_is_nan_f(k10d_f32_bits(b))) ? 1 : 0;
}
int __eqsf2(float a, float b) {
    uint32_t ua = k10d_f32_bits(a), ub = k10d_f32_bits(b);
    if (k10d_is_nan_f(ua) || k10d_is_nan_f(ub)) return 1;
    return (int)(uint32_t)soft_float_compare(ua, ub);
}
int __nesf2(float a, float b) { return __eqsf2(a, b); }
int __ltsf2(float a, float b) {
    uint32_t ua = k10d_f32_bits(a), ub = k10d_f32_bits(b);
    if (k10d_is_nan_f(ua) || k10d_is_nan_f(ub)) return 1;
    return (int)(uint32_t)soft_float_compare(ua, ub);
}
int __lesf2(float a, float b) { return __ltsf2(a, b); }
int __gtsf2(float a, float b) {
    uint32_t ua = k10d_f32_bits(a), ub = k10d_f32_bits(b);
    if (k10d_is_nan_f(ua) || k10d_is_nan_f(ub)) return -1;
    return (int)(uint32_t)soft_float_compare(ua, ub);
}
int __gesf2(float a, float b) { return __gtsf2(a, b); }

int __unorddf2(double a, double b) {
    uint64_t ua = k10d_f64_bits(a), ub = k10d_f64_bits(b);
    return (k10d_is_nan_d((uint32_t)(ua >> 32), (uint32_t)ua) ||
            k10d_is_nan_d((uint32_t)(ub >> 32), (uint32_t)ub)) ? 1 : 0;
}
int __eqdf2(double a, double b) {
    uint64_t ua = k10d_f64_bits(a), ub = k10d_f64_bits(b);
    uint32_t ah = (uint32_t)(ua >> 32), al = (uint32_t)ua;
    uint32_t bh = (uint32_t)(ub >> 32), bl = (uint32_t)ub;
    if (k10d_is_nan_d(ah, al) || k10d_is_nan_d(bh, bl)) return 1;
    return (int)soft_double_compare4(ah, al, bh, bl);
}
int __nedf2(double a, double b) { return __eqdf2(a, b); }
int __ledf2(double a, double b) { return __eqdf2(a, b); }
int __gedf2(double a, double b) {
    uint64_t ua = k10d_f64_bits(a), ub = k10d_f64_bits(b);
    uint32_t ah = (uint32_t)(ua >> 32), al = (uint32_t)ua;
    uint32_t bh = (uint32_t)(ub >> 32), bl = (uint32_t)ub;
    if (k10d_is_nan_d(ah, al) || k10d_is_nan_d(bh, bl)) return -1;
    return (int)soft_double_compare4(ah, al, bh, bl);
}

/* Exact 64-bit shift helpers (pure 32-bit word ops so GCC never emits recursive shifts) */
unsigned long long __ashldi3(unsigned long long a, int b) {
    if (b <= 0) return a;
    if (b >= 64) return 0ULL;
    union { unsigned long long u64; struct { uint32_t hi, lo; } w; } x;
    x.u64 = a;
    if (b >= 32) {
        x.w.hi = x.w.lo << (b - 32);
        x.w.lo = 0u;
    } else {
        x.w.hi = (x.w.hi << b) | (x.w.lo >> (32 - b));
        x.w.lo = x.w.lo << b;
    }
    return x.u64;
}
unsigned long long __lshrdi3(unsigned long long a, int b) {
    if (b <= 0) return a;
    if (b >= 64) return 0ULL;
    union { unsigned long long u64; struct { uint32_t hi, lo; } w; } x;
    x.u64 = a;
    if (b >= 32) {
        x.w.lo = x.w.hi >> (b - 32);
        x.w.hi = 0u;
    } else {
        x.w.lo = (x.w.lo >> b) | (x.w.hi << (32 - b));
        x.w.hi = x.w.hi >> b;
    }
    return x.u64;
}
long long __ashrdi3(long long a, int b) {
    if (b <= 0) return a;
    union { long long s64; struct { int32_t hi; uint32_t lo; } w; } x;
    x.s64 = a;
    if (b >= 64) {
        x.w.hi = (x.w.hi < 0) ? -1 : 0;
        x.w.lo = (uint32_t)x.w.hi;
    } else if (b >= 32) {
        x.w.lo = (uint32_t)(x.w.hi >> (b - 32));
        x.w.hi = (x.w.hi < 0) ? -1 : 0;
    } else {
        x.w.lo = (x.w.lo >> b) | ((uint32_t)x.w.hi << (32 - b));
        x.w.hi = x.w.hi >> b;
    }
    return x.s64;
}

static void k10d_udivmod64(uint64_t n, uint64_t d, uint64_t *q_out, uint64_t *r_out) {
    if (d == 0ULL) {
        if (q_out) *q_out = 0xffffffffffffffffULL;
        if (r_out) *r_out = n;
        return;
    }
    uint64_t q = 0ULL, r = 0ULL;
    for (int i = 63; i >= 0; i--) {
        r = (r << 1) | ((n >> i) & 1ULL);
        if (r >= d) {
            r -= d;
            q |= (1ULL << i);
        }
    }
    if (q_out) *q_out = q;
    if (r_out) *r_out = r;
}
unsigned long long __udivdi3(unsigned long long n, unsigned long long d) {
    uint64_t q = 0ULL;
    k10d_udivmod64(n, d, &q, NULL);
    return q;
}
unsigned long long __umoddi3(unsigned long long n, unsigned long long d) {
    uint64_t r = 0ULL;
    k10d_udivmod64(n, d, NULL, &r);
    return r;
}
long long __divdi3(long long n, long long d) {
    int neg = 0;
    uint64_t un = (n < 0) ? (neg ^= 1, (uint64_t)(-(n + 1LL)) + 1ULL) : (uint64_t)n;
    uint64_t ud = (d < 0) ? (neg ^= 1, (uint64_t)(-(d + 1LL)) + 1ULL) : (uint64_t)d;
    uint64_t q = 0ULL;
    k10d_udivmod64(un, ud, &q, NULL);
    return neg ? -(long long)q : (long long)q;
}
long long __moddi3(long long n, long long d) {
    int neg = (n < 0);
    uint64_t un = neg ? ((uint64_t)(-(n + 1LL)) + 1ULL) : (uint64_t)n;
    uint64_t ud = (d < 0) ? ((uint64_t)(-(d + 1LL)) + 1ULL) : (uint64_t)d;
    uint64_t r = 0ULL;
    k10d_udivmod64(un, ud, NULL, &r);
    return neg ? -(long long)r : (long long)r;
}

/* ---- minimal float math for Lua LUA_32BITS (32-bit float lua_Number) ---- */
float floorf(float x) {
    if (x != x) return x;
    int32_t i = (int32_t)x;
    if ((float)i > x) i--;
    return (float)i;
}
float ceilf(float x) {
    if (x != x) return x;
    int32_t i = (int32_t)x;
    if ((float)i < x) i++;
    return (float)i;
}
float fabsf(float x) { return x < 0.0f ? -x : x; }
float fmodf(float x, float y) {
    if (y == 0.0f) return 0.0f / 0.0f;
    int32_t q = (int32_t)(x / y);
    return x - (float)q * y;
}
float frexpf(float x, int *exp) {
    union { float f; uint32_t u; } v;
    v.f = x;
    if (x == 0.0f) { *exp = 0; return 0.0f; }
    int e = (int)((v.u >> 23) & 0xff) - 126;
    *exp = e;
    v.u = (v.u & 0x807fffffu) | (126u << 23);
    return v.f;
}
float ldexpf(float x, int exp) {
    while (exp > 0) { x *= 2.0f; exp--; }
    while (exp < 0) { x *= 0.5f; exp++; }
    return x;
}
float sqrtf(float x) {
    if (x <= 0.0f) return x == 0.0f ? 0.0f : (0.0f / 0.0f);
    float g = x * 0.5f + 0.5f;
    for (int i = 0; i < 12; i++) g = 0.5f * (g + x / g);
    return g;
}
float logf(float x) {
    if (x <= 0.0f) return -1e38f;
    int e = 0;
    float m = frexpf(x, &e);
    /* ln(m) around 1 via artanh series: y = (m-1)/(m+1) */
    float y = (m - 1.0f) / (m + 1.0f);
    float y2 = y * y;
    float s = y;
    float term = y;
    for (int k = 3; k <= 15; k += 2) {
        term *= y2;
        s += term / (float)k;
    }
    return 2.0f * s + (float)e * 0.69314718f;
}
float log10f(float x) { return logf(x) * 0.43429448f; }
float log2f(float x)  { return logf(x) * 1.44269504f; }
float expf(float x) {
    if (x > 88.0f) return 1e38f;
    if (x < -88.0f) return 0.0f;
    int k = (int)(x * 1.44269504f + (x >= 0.0f ? 0.5f : -0.5f));
    float r = x - (float)k * 0.69314718f;
    float s = 1.0f, term = 1.0f;
    for (int i = 1; i <= 10; i++) {
        term *= r / (float)i;
        s += term;
    }
    return ldexpf(s, k);
}
float powf(float a, float b) {
    if (b == 0.0f) return 1.0f;
    if (a == 0.0f) return 0.0f;
    int bi = (int)b;
    if ((float)bi == b && bi >= -32 && bi <= 32) {
        float res = 1.0f, base = a;
        int n = bi < 0 ? -bi : bi;
        while (n) {
            if (n & 1) res *= base;
            base *= base;
            n >>= 1;
        }
        return bi < 0 ? 1.0f / res : res;
    }
    if (a < 0.0f) return 0.0f / 0.0f;
    return expf(b * logf(a));
}
static float reduce_pi(float x) {
    const float two_pi = 6.2831853f;
    int32_t k = (int32_t)(x / two_pi);
    x -= (float)k * two_pi;
    if (x > 3.14159265f) x -= two_pi;
    if (x < -3.14159265f) x += two_pi;
    return x;
}
float sinf(float x) {
    x = reduce_pi(x);
    float x2 = x * x, s = x, t = x;
    for (int k = 1; k <= 6; k++) {
        t = -t * x2 / (float)((2 * k) * (2 * k + 1));
        s += t;
    }
    return s;
}
float cosf(float x) { return sinf(x + 1.5707963f); }
float tanf(float x) { return sinf(x) / cosf(x); }
float atanf(float x) {
    int neg = 0, inv = 0;
    if (x < 0.0f) { neg = 1; x = -x; }
    if (x > 1.0f) { inv = 1; x = 1.0f / x; }
    float x2 = x * x, s = x, t = x;
    for (int k = 1; k <= 10; k++) {
        t = -t * x2;
        s += t / (float)(2 * k + 1);
    }
    if (inv) s = 1.5707963f - s;
    return neg ? -s : s;
}
float atan2f(float y, float x) {
    if (x > 0.0f) return atanf(y / x);
    if (x < 0.0f) return atanf(y / x) + (y >= 0.0f ? 3.14159265f : -3.14159265f);
    return y > 0.0f ? 1.5707963f : (y < 0.0f ? -1.5707963f : 0.0f);
}
float asinf(float x) { return atan2f(x, sqrtf(1.0f - x * x)); }
float acosf(float x) { return 1.5707963f - asinf(x); }

/* ---- minimal snprintf for Lua string.format & number-to-string ---- */
static void put_ch(char *buf, size_t sz, size_t *pos, char c) {
    if (*pos + 1 < sz) buf[*pos] = c;
    (*pos)++;
}
static void put_str(char *buf, size_t sz, size_t *pos, const char *s, int width, int left, char pad) {
    int len = (int)strlen(s);
    int padn = width > len ? width - len : 0;
    if (!left) while (padn-- > 0) put_ch(buf, sz, pos, pad);
    while (*s) put_ch(buf, sz, pos, *s++);
    if (left) while (padn-- > 0) put_ch(buf, sz, pos, ' ');
}
int vsnprintf(char *buf, size_t sz, const char *fmt, va_list ap) {
    size_t pos = 0;
    if (sz == 0) buf = NULL;
    for (; *fmt; fmt++) {
        if (*fmt != '%') { put_ch(buf, sz, &pos, *fmt); continue; }
        fmt++;
        int left = 0, width = 0, prec = -1;
        char pad = ' ';
        while (*fmt == '-' || *fmt == '0' || *fmt == '+' || *fmt == ' ' || *fmt == '#') {
            if (*fmt == '-') left = 1;
            else if (*fmt == '0') pad = '0';
            fmt++;
        }
        while (isdigit((unsigned char)*fmt)) { width = width * 10 + (*fmt - '0'); fmt++; }
        if (*fmt == '.') {
            fmt++; prec = 0;
            while (isdigit((unsigned char)*fmt)) { prec = prec * 10 + (*fmt - '0'); fmt++; }
        }
        while (*fmt == 'l' || *fmt == 'h' || *fmt == 'z') fmt++;
        char tmp[64];
        switch (*fmt) {
        case '%': put_ch(buf, sz, &pos, '%'); break;
        case 'c': put_ch(buf, sz, &pos, (char)va_arg(ap, int)); break;
        case 's': {
            const char *s = va_arg(ap, const char *);
            if (!s) s = "(null)";
            if (prec >= 0) {
                int i = 0;
                while (s[i] && i < prec) { put_ch(buf, sz, &pos, s[i++]); }
            } else {
                put_str(buf, sz, &pos, s, width, left, ' ');
            }
            break;
        }
        case 'd': case 'i': {
            long v = va_arg(ap, long);
            unsigned long uv = v < 0 ? (unsigned long)(-v) : (unsigned long)v;
            int idx = 63; tmp[idx] = '\0';
            do { tmp[--idx] = (char)('0' + (uv % 10)); uv /= 10; } while (uv);
            if (v < 0) tmp[--idx] = '-';
            put_str(buf, sz, &pos, &tmp[idx], width, left, pad);
            break;
        }
        case 'u': case 'x': case 'X': case 'o': case 'p': {
            unsigned long uv = (*fmt == 'p') ? (uintptr_t)va_arg(ap, void *) : va_arg(ap, unsigned long);
            unsigned base = (*fmt == 'o') ? 8u : ((*fmt == 'u') ? 10u : 16u);
            const char *digs = (*fmt == 'X') ? "0123456789ABCDEF" : "0123456789abcdef";
            int idx = 63; tmp[idx] = '\0';
            do { tmp[--idx] = digs[uv % base]; uv /= base; } while (uv);
            if (*fmt == 'p') { tmp[--idx] = 'x'; tmp[--idx] = '0'; }
            put_str(buf, sz, &pos, &tmp[idx], width, left, pad);
            break;
        }
        case 'f': case 'g': case 'G': case 'e': case 'E': {
            double dv = va_arg(ap, double);
            int p = (prec >= 0) ? prec : 6;
            if (p > 6) p = 6;
            int idx = 0;
            if (dv < 0.0) { tmp[idx++] = '-'; dv = -dv; }
            unsigned long ip = (unsigned long)dv;
            double fp = dv - (double)ip;
            char ibuf[24]; int ii = 23; ibuf[ii] = '\0';
            do { ibuf[--ii] = (char)('0' + (ip % 10)); ip /= 10; } while (ip);
            while (ibuf[ii]) tmp[idx++] = ibuf[ii++];
            if (p > 0) {
                tmp[idx++] = '.';
                for (int k = 0; k < p; k++) {
                    fp *= 10.0;
                    int d = (int)fp;
                    if (d > 9) d = 9;
                    tmp[idx++] = (char)('0' + d);
                    fp -= (double)d;
                }
                if (*fmt == 'g' || *fmt == 'G') {
                    while (idx > 1 && tmp[idx - 1] == '0') idx--;
                    if (tmp[idx - 1] == '.') idx--;
                }
            }
            tmp[idx] = '\0';
            put_str(buf, sz, &pos, tmp, width, left, pad);
            break;
        }
        default:
            put_ch(buf, sz, &pos, '%');
            put_ch(buf, sz, &pos, *fmt);
            break;
        }
    }
    if (buf && sz > 0) buf[pos < sz ? pos : sz - 1] = '\0';
    return (int)pos;
}
int snprintf(char *buf, size_t sz, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int r = vsnprintf(buf, sz, fmt, ap);
    va_end(ap);
    return r;
}

/* Stubs for Lua panic/exit/stdio */
void abort(void) { for (;;) {} }
void exit(int code) { (void)code; for (;;) {} }
char *getenv(const char *name) { (void)name; return NULL; }
/* Real K10D SDRAM heap allocator (with 8-byte size header for realloc).
 * Weak fallback allows standalone link tests without the full RTOS heap. */
extern void *heap_alloc(void *size);
extern void  heap_free(void *ptr);

static int k10d_stderr_dummy;
static uint32_t g_heap_cur_bytes;
static uint32_t g_heap_peak_bytes;
static uint32_t g_heap_allocs;
static uint32_t g_heap_frees;
FILE *stdin;
FILE *stderr;
FILE *stdout;

extern uint8_t __custom_bss_start[];
extern uint8_t __custom_bss_end[];

void k10d_heap_get_stats(uint32_t *cur, uint32_t *peak,
                         uint32_t *allocs, uint32_t *frees,
                         uint32_t *bss_bytes) {
    if (cur)       *cur       = g_heap_cur_bytes;
    if (peak)      *peak      = g_heap_peak_bytes;
    if (allocs)    *allocs    = g_heap_allocs;
    if (frees)     *frees     = g_heap_frees;
    if (bss_bytes) *bss_bytes = (uint32_t)(uintptr_t)(__custom_bss_end - __custom_bss_start);
}

/* ---- Observable stripped-stub sentinel (Ferro audit ask, d357) ----
 * Counts every call routed to _k10d_stripped_stub and records the last 8 caller return addresses (rp)
 * so any unexpected call into a stripped GUI/PTP/jig symbol fails loudly in Diagnostics & CI tests. */
#define K10D_STUB_LOG_MAGIC 0x53545542U /* 'STUB' */

typedef struct {
    uint32_t magic;
    uint32_t hits;
    uint32_t callers[8];
} k10d_stub_log_t;

static volatile k10d_stub_log_t g_stub_log;

__attribute__((noinline, noipa))
uint32_t k10d_stripped_stub_record(uint32_t caller) {
    if (g_stub_log.magic != K10D_STUB_LOG_MAGIC) {
        g_stub_log.magic = K10D_STUB_LOG_MAGIC;
        g_stub_log.hits  = 0U;
        for (int i = 0; i < 8; i++) g_stub_log.callers[i] = 0U;
    }
    uint32_t idx = g_stub_log.hits;
    g_stub_log.callers[idx & 7U] = caller;
    g_stub_log.hits = idx + 1U;
    return 0U;
}

uint32_t k10d_stripped_stub_get_stats(uint32_t callers_out[8]) {
    if (g_stub_log.magic != K10D_STUB_LOG_MAGIC) {
        if (callers_out) {
            for (int i = 0; i < 8; i++) callers_out[i] = 0U;
        }
        return 0U;
    }
    if (callers_out) {
        for (int i = 0; i < 8; i++) callers_out[i] = g_stub_log.callers[i];
    }
    return g_stub_log.hits;
}

void k10d_libc_shim_init(void) {
    /* Preserve any pre-init _k10d_stripped_stub hits (e.g. boot static constructors @ 0x100080c2)
     * across custom SDRAM .bss zeroing. */
    k10d_stub_log_t saved_stub;
    saved_stub.magic = g_stub_log.magic;
    saved_stub.hits  = g_stub_log.hits;
    for (int i = 0; i < 8; i++) saved_stub.callers[i] = g_stub_log.callers[i];

    /* Zero custom SDRAM .bss segment before any LVGL/Lua static globals are read */
    uint8_t *p = __custom_bss_start;
    while (p < __custom_bss_end) {
        *p++ = 0;
    }

    if (saved_stub.magic == K10D_STUB_LOG_MAGIC) {
        g_stub_log.magic = K10D_STUB_LOG_MAGIC;
        g_stub_log.hits  = saved_stub.hits;
        for (int i = 0; i < 8; i++) g_stub_log.callers[i] = saved_stub.callers[i];
    } else {
        g_stub_log.magic = K10D_STUB_LOG_MAGIC;
        g_stub_log.hits  = 0U;
    }
    stdin  = (FILE *)&k10d_stderr_dummy;
    stderr = (FILE *)&k10d_stderr_dummy;
    stdout = (FILE *)&k10d_stderr_dummy;
    errno  = 0;
}

void *malloc(size_t n) {
    if (n == 0) n = 1;
    uint32_t *hdr = (uint32_t *)heap_alloc((void *)(uintptr_t)(n + 8u));
    if (!hdr) return NULL;
    hdr[0] = (uint32_t)n;
    hdr[1] = 0x4B313044u; /* 'K10D' */
    g_heap_allocs++;
    g_heap_cur_bytes += (uint32_t)n;
    if (g_heap_cur_bytes > g_heap_peak_bytes) {
        g_heap_peak_bytes = g_heap_cur_bytes;
    }
    return (void *)(hdr + 2);
}

void free(void *p) {
    if (!p) return;
    uint32_t *hdr = ((uint32_t *)p) - 2;
    if (hdr[1] == 0x4B313044u) {
        uint32_t sz = hdr[0];
        hdr[1] = 0xDEAD4B31u;
        g_heap_frees++;
        if (g_heap_cur_bytes >= sz) g_heap_cur_bytes -= sz;
        else g_heap_cur_bytes = 0;
    }
    heap_free((void *)hdr);
}

void *realloc(void *p, size_t n) {
    if (!p) return malloc(n);
    if (n == 0) { free(p); return NULL; }
    uint32_t *hdr = ((uint32_t *)p) - 2;
    size_t old_n = (size_t)hdr[0];
    if (n <= old_n) return p;
    void *np = malloc(n);
    if (!np) return NULL;
    memcpy(np, p, old_n);
    free(p);
    return np;
}

/* LVGL LV_STDLIB_CUSTOM hooks -> K10D SDRAM heap */
void lv_mem_init(void) {}
void lv_mem_deinit(void) {}
void *lv_malloc_core(size_t size) { return malloc(size); }
void *lv_realloc_core(void *p, size_t new_size) { return realloc(p, new_size); }
void  lv_free_core(void *p) { free(p); }
void  lv_mem_monitor_core(void *mon_p) { (void)mon_p; }
int   lv_mem_test_core(void) { return 0; }
int fprintf(FILE *f, const char *fmt, ...) { (void)f; (void)fmt; return 0; }
size_t fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream) {
    (void)ptr; (void)size; (void)stream; return nmemb;
}
int fflush(FILE *stream) { (void)stream; return 0; }
int getc(FILE *stream) { (void)stream; return EOF; }
int ungetc(int c, FILE *stream) { (void)c; (void)stream; return EOF; }
char *fgets(char *s, int size, FILE *stream) { (void)s; (void)size; (void)stream; return NULL; }
int ferror(FILE *stream) { (void)stream; return 1; }
int feof(FILE *stream) { (void)stream; return 1; }
FILE *fopen(const char *path, const char *mode) { (void)path; (void)mode; return NULL; }
FILE *freopen(const char *path, const char *mode, FILE *f) { (void)path; (void)mode; (void)f; return NULL; }
int fclose(FILE *f) { (void)f; return 0; }
size_t fread(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    (void)ptr; (void)size; (void)nmemb; (void)stream; return 0;
}
time_t time(time_t *t) { if (t) *t = 0; return 0; }
clock_t clock(void) { return 0; }
