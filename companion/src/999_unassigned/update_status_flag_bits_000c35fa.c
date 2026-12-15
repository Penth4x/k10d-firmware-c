/* @k10d update_status_flag_bits_000c35fa @ 0x000c35fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bits in DAT_0003c181 and DAT_0003c58b based on conditions in DAT_0003c18e
 *   and other status bytes.
 * summary:
 *   The function checks combinations of bits in DAT_0003c18e, DAT_0003c4df, DAT_0003c589,
 *   and DAT_0003c129. Depending on these conditions, it sets bit 6 (0x40) or bit 7 (0x80)
 *   of DAT_0003c181 and sets bit 1 (value 2) of DAT_0003c58b. No external calls are made;
 *   it only manipulates these global variables.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flag_bits_000c35fa(void)

{
  if (((BITS8(0x3c18e).b5 != 0)) && ((BITS8(0x3c18e).b3 == 0))) {
    if (((BITS8(0x3c18e).b7 != 0)) && ((BITS8(0x3c4df).b3 == 0))) {
      BITS8(0x3c181).b6 = 1;
    }
    BITS8(0x3c58b).b1 = 1;
  }
  if ((((BITS8(0x3c18e).b4 != 0)) && ((BITS8(0x3c18e).b2 == 0))) && ((BITS8(0x3c181).b6 == 0))) {
    if (((BITS8(0x3c589).b0 == 0)) || ((BITS8(0x3c129).b0 != 0))) {
      if ((BITS8(0x3c58b).b1 != 0)) {
        BITS8(0x3c181).b7 = 1;
      }
    }
    else if (((BITS8(0x3c58b).b1 != 0)) || ((BITS8(0x3c58b).b6 != 0))) {
      BITS8(0x3c181).b7 = 1;
    }
    BITS8(0x3c58b).b1 = 1;
  }
  return;
}
