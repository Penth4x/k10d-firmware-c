/* GNU soft-float bridge: the FR30 gcc mirror has no libgcc.a, so double
 * arithmetic emits ___muldf3 etc. FR30 gcc passes/returns double in register
 * pairs -- the pair ABI lib911 used. The restored decompiled bodies (renamed
 * to their true lib911 semantics per scripts/data/lib911_in_stock.tsv)
 * implement the IEEE-754 algorithms on u32 word pairs. Each helper bit-casts
 * and calls the accurate-named body. GNU-lane only; no stock bytes run.
 */
#include "runtime_decls.h"
#include <stddef.h>

typedef unsigned long long u64;
typedef unsigned int u32;
typedef long long s64;

static u64 b64(double d) { union { double d; u64 u; } x; x.d = d; return x.u; }
static double f64(u64 u) { union { double d; u64 u; } x; x.u = u; return x.d; }

double __adddf3(double a, double b)
{ return f64(soft_double_add((u32)(b64(a)>>32), (u32)b64(a), (u32)(b64(b)>>32), (u32)b64(b))); }
double __subdf3(double a, double b)
{ return f64(soft_double_subtract((u32)(b64(a)>>32), (u32)b64(a), (u32)(b64(b)>>32), (u32)b64(b))); }
double __muldf3(double a, double b)
{ return f64((u64)soft_double_multiply((u32)(b64(a)>>32), (u32)b64(a), (u32)(b64(b)>>32), (u32)b64(b))); }
double __divdf3(double a, double b)
{ return f64((u64)soft_double_divide((u32)(b64(a)>>32), (u32)b64(a), (u32)(b64(b)>>32), (u32)b64(b))); }

int __ltdf2(double a, double b)
{
	int c = soft_double_compare4((u32)(b64(a)>>32), (u32)b64(a), (u32)(b64(b)>>32), (u32)b64(b));
	if (c) return c < 0 ? -1 : (c > 0 ? 1 : 0);
	return 0;
}
int __gtdf2(double a, double b) { int c = __ltdf2(a, b); return -c; }

double __extendsfdf2(float f)
{ union { float f; u32 u; } x; x.f = f; return f64((u64)soft_float_to_double(x.u)); }
int __fixdfsi(double a)
{ return soft_double_to_int((u32)(b64(a)>>32), (u32)b64(a)); }
double __floatsidf(int i)
{ return f64((u64)soft_int_to_double(i)); }
double __floatunsidf(unsigned int u)
{ return f64((u64)soft_uint_to_double(u)); }

/* strncpy: cpu/src references it via the funcs.h FUN_1054534e macro; the
 * restored body defines FUN_1054534e. Declare and forward (cnames.c cannot
 * name it -- funcs.h macro-izes it there). */
extern void FUN_1054534e(int d, int s, int n);
char *strncpy(char *d, const char *s, size_t n)
{ FUN_1054534e((int)d, (int)s, (int)n); return d; }

/* errno: the decompiled sscanf references it; nothing defines it GNU-side.
 * A writable int is semantically safe (error signaling only). */
int errno;
