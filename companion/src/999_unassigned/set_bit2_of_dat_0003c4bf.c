/* @k10d set_bit2_of_dat_0003c4bf @ 0x000f60ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally sets bit 2 (value 4) of the global flag word at DAT_0003c4bf based on
 *   several other flag bits.
 * summary:
 *   The function evaluates a nested decision tree over multiple single-byte global flags
 *   (DAT_0003c022, DAT_0003c193, DAT_0003c18e, DAT_0003c58b, DAT_0003c198, DAT_0003c58c,
 *   DAT_0003c4de, DAT_0003c028). Depending on the combination of set/clear bits, it may OR
 *   the value 4 into DAT_0003c4bf. No other side effects or memory writes occur. The role
 *   of the individual flag bytes is not determinable from this code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void set_bit2_of_dat_0003c4bf(void)

{
  if ((((BITS8(0x3c022).b5 == 0)) || ((BITS8(0x3c193).b0 == 0))) ||
     (((BITS8(0x3c18e).b5 == 0) && ((BITS8(0x3c18e).b4 == 0))))) {
    if ((((BITS8(0x3c58b).b4 == 0)) || ((BITS8(0x3c198).b0 == 0))) &&
       (((BITS8(0x3c58b).b2 == 0) || ((BITS8(0x3c58b).b1 == 0))))) {
      if (((BITS8(0x3c198).b0 == 0)) && ((BITS8(0x3c58b).b1 == 0))) {
        if ((((BITS8(0x3c58c).b0 != 0)) && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c028).b2 != 0))) {
          BITS8(0x3c4bf).b2 = 1;
        }
      }
      else {
        BITS8(0x3c4bf).b2 = 1;
      }
    }
    else if ((BITS8(0x3c028).b0 != 0)) {
      BITS8(0x3c4bf).b2 = 1;
    }
  }
  else if ((BITS8(0x3c18e).b0 == 0)) {
    if (((BITS8(0x3c198).b0 != 0)) || ((BITS8(0x3c58b).b1 != 0))) {
      BITS8(0x3c4bf).b2 = 1;
    }
  }
  else if ((BITS8(0x3c028).b0 != 0)) {
    BITS8(0x3c4bf).b2 = 1;
  }
  return;
}
