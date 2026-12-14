/* lib911 single-float compare, stock 0x10544534.
 *
 * The routine returns nothing useful in r4; its result is the condition codes, which stock
 * branches on right after the call:  C = (a < b),  Z = (a == b).  Values are ordered as IEEE
 * bit patterns by sign then magnitude; an exponent of 0 means zero (the mantissa is ignored,
 * so +0, -0 and denormals all compare equal to each other).
 *
 * lib911_fcmp() returns -1 / 0 / 1 for a < b / a == b / a > b, so a stock
 *   bc  -> lib911_fcmp(a,b) <  0      bnc -> lib911_fcmp(a,b) >= 0
 *   bls -> lib911_fcmp(a,b) <= 0      bhi -> lib911_fcmp(a,b) >  0
 *   beq -> lib911_fcmp(a,b) == 0      bne -> lib911_fcmp(a,b) != 0
 */
#ifndef LIB911_FCMP_H
#define LIB911_FCMP_H

#include <stdint.h>

static int lib911_fcmp(uint32_t a, uint32_t b)
{
  uint32_t ea = (a >> 23) & 0xff, eb = (b >> 23) & 0xff;
  uint32_t ma = a << 1, mb = b << 1;
  int sa = (int)(a >> 31), sb = (int)(b >> 31);

  if (eb == 0) {
    if (ea == 0) return 0;
    return sa ? -1 : 1;
  }
  if (sb) {
    if (!sa) return 1;
    return (mb < ma) ? -1 : (mb == ma ? 0 : 1);
  }
  if (sa || ma == 0) return -1;
  return (ma < mb) ? -1 : (ma == mb ? 0 : 1);
}

#endif
