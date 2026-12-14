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
  if ((IO8(0x3ce06) & 0x10) == 0) {
    IO8(0x3ce00) = IO8(0x3ce00) & 0xf7;
  }
  IO8(0x3ce00) = IO8(0x3ce00) | 0x10;
  IO8(0x3ce07) = IO8(0x3ce07) | 2;
  return;
}
