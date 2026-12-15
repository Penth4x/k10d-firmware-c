/* @k10d set_flag_bits_in_dat_0003ce00 @ 0x000ce106
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 4 of DAT_0003ce00 and bit 1 of DAT_0003ce07, conditionally clearing bit 3 of
 *   DAT_0003ce00 first.
 * summary:
 *   The function checks if bit 4 of DAT_0003ce06 is clear. If so, it clears bit 3 of
 *   DAT_0003ce00. It then unconditionally sets bit 4 of DAT_0003ce00 and bit 1 of
 *   DAT_0003ce07. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void set_flag_bits_in_dat_0003ce00(void)

{
  if ((BITS8(0x3ce06).b4 == 0)) {
    BITS8(0x3ce00).b3 = 0;
  }
  BITS8(0x3ce00).b4 = 1;
  BITS8(0x3ce07).b1 = 1;
  return;
}
