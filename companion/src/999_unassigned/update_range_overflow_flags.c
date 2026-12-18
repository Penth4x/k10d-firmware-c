/* @k10d update_range_overflow_flags @ 0x000dd0c6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets bits 0x40 and 0x80 in a status word if input values exceed signed bounds, and
 *   toggles a related flag based on those results.
 * summary:
 *   The function compares two signed values (_DAT_0003f36a) against upper and lower bounds
 *   (_DAT_0003c820, _DAT_0003c824). If the value is outside the range, it sets bit 0x40 or
 *   0x80 in DAT_0003c80f. It then checks bit 0x10 of DAT_0003f362; if set, it sets or
 *   clears bit 0x40 of DAT_0003c805 depending on whether the overflow flags were triggered.
 *   No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_range_overflow_flags(void)

{
  if ((unsigned long)IO16(0x3f36a) < IO32(0x3c820)) {
    BITS8(0x3c80f).b6 = 1;
  }
  if (IO32(0x3c820) < -(unsigned long)IO16(0x3f36a)) {
    BITS8(0x3c80f).b6 = 1;
  }
  if ((unsigned long)IO16(0x3f36a) < IO32(0x3c824)) {
    BITS8(0x3c80f).b7 = 1;
  }
  if (IO32(0x3c824) < -(unsigned long)IO16(0x3f36a)) {
    BITS8(0x3c80f).b7 = 1;
  }
  if ((BITS8(0x3f362).b4 != 0)) {
    if (((BITS8(0x3c80f).b6 == 0)) && ((BITS8(0x3c80f).b7 == 0))) {
      BITS8(0x3c805).b6 = 1;
    }
    else {
      BITS8(0x3c805).b6 = 0;
    }
  }
  return;
}
