/* @k10d log10_10544eca @ 0x10544eca
 * name: log10_10544eca (identified from the code: Cody-Waite log10; replaces softfloat_poly, a decompile of the
 *       same function from 4 bytes into it, 0x10544ece)
 * unit: 294_runtime_lib_fatfs_lens_update
 * purpose:
 * Base-10 logarithm of a double. Not lib911's log10 (the code differs); the firmware's own, sitting next to the
 * library in stock and using the library's errno and double arithmetic (__muld, __addd, ...).
 * summary:
 * NaN / +inf return the argument (a negative infinity becomes NaN, errno 0x1d); zero returns -inf (errno 0x21);
 * a negative or denormal argument returns NaN (errno 0x1d). Otherwise x = 2^n * m, m in [sqrt(1/2), sqrt(2));
 * z = (m-1)/(m+1), w = z*z; ln(m) = (p(w)*w*z - (m-1)*z) + (m-1) with p the series 2/3, 2/5, ... (table at
 * 0x106221fc in stock ROM, highest coefficient first at +0x30); log10(x) = ln(m)*log10(e) + n*log10(2), each
 * constant split into a high and a low part. Every operation is written in stock's order, so fcc emits the
 * same library calls on the same operands and the result is bit-identical.
 * @end
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

extern int errno;                       /* lib911's errno (0x80014a70, placed where stock linked it) */

typedef union { double d; uint16_t h[4]; uint32_t w[2]; } dbits;

static double from_bits(uint32_t hi, uint32_t lo) { dbits u; u.w[0] = hi; u.w[1] = lo; return u.d; }

double log10_10544eca(double x)
{
  const double *coef = (const double *)0x106221fc/*ROM: series coefficients 2/3 .. 2/15*/;
  const double sqrt_half = *(const double *)0x106221f4/*ROM*/;
  dbits u;
  int e, n, k;
  double t, a, z, w, p, y, acc;

  u.d = x;
  e = (int16_t)u.h[0];
  if ((e & 0x7ff0) == 0x7ff0) {                /* NaN or infinity */
    if (e > 0) return x;
    errno = 0x1d;
    u.h[0] = (uint16_t)(u.h[0] | 8);
    return u.d;
  }
  if (e < 0x10) {                              /* zero, denormal, or negative */
    if ((e & 0x7ff0) == 0) {
      errno = 0x21;
      u.w[0] = 0xfff00000; u.w[1] = 0;         /* -inf */
      return u.d;
    }
    errno = 0x1d;
    u.h[0] = 0x7ff8;                           /* NaN */
    return u.d;
  }
  n = (e >> 4) - 0x3ff;
  u.h[0] = (uint16_t)((e & 0xf) + 0x3fe0);     /* m in [0.5, 1) */
  if (u.d < sqrt_half)
    u.h[0] = (uint16_t)(u.h[0] + 0x10);        /* m *= 2 */
  else
    n = n + 1;
  t = (double)n;
  a = u.d - 1.0;
  z = a / (u.d + 1.0);
  w = z * z;
  p = coef[6];
  for (k = 5; k >= 0; k--)
    p = p * w + coef[k];
  y = (p * w * z - a * z) + a;                 /* ln(m) */
  acc = y * from_bits(0x3ccc654d, 0x56eaabeb) + t * from_bits(0x3d0fde62, 0x3e2566b0);  /* low parts */
  acc = acc + y * from_bits(0x3fdbcb7b, 0x1526e500);                                    /* log10(e) high */
  return t * from_bits(0x3fd34413, 0x509f7900) + acc;                                   /* log10(2) high */
}
