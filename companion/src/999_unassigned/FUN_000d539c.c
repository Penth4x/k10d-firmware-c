/* @k10d FUN_000d539c @ 0x000d539c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_000d539c(void)

{
  undefined4 uVar1;
  
  uVar1 = 2;
  compute_signed_delta_and_store();
  IO8(0x3cbb7) = IO8(0x3cbb7) & 0xdf;
  accumulate_signed_delta();
  if ((IO8(0x3ce00) & 1) != 0) {
    accumulate_dat_0003cbf0();
  }
  accumulate_signed_offset_adjustments();
  if (((IO8(0x3ce01) & 0x20) != 0) && ((IO8(0x3cbd3) & 0x10) != 0)) {
    accumulate_signed_offset();
  }
  compute_signed_product_with_offset();
  if (((IO8(0x3cb80) & 0x40) == 0) &&
     (((((IO8(0x3ce06) & 8) != 0 || ((IO8(0x3cbd3) & 0xf) == 0)) ||
       (((IO8(0x3cbd3) & 0xf) < 3 && ((IO8(0x3cb80) & 2) != 0)))) ||
      (((2 < (IO8(0x3cbd3) & 0xf) && ((IO8(0x3cb80) & 2) != 0)) &&
       ((ushort)((ushort)IO8(0x3f1bb) * 2) <= IO16(0x3ccd4))))))) {
    IO8(0x3cb80) = IO8(0x3cb80) | 1;
    uVar1 = 3;
  }
  return uVar1;
}
