/* @k10d FUN_000d5236 @ 0x000d5236
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_000d5236(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((((IO8(0x3ce01) & 0x20) == 0) || ((IO8(0x3f259) & 2) != 0)) && ((IO8(0x3f258) & 4) != 0)) {
    compute_four_derived_values();
    accumulate_flag_based_offset();
    update_status_bits_from_flags();
    if ((IO8(0x3cb9b) & 0x20) == 0) {
      IO16(0x3ccc2) = sum_four_dat_words();
      if ((IO8(0x3f258) & 8) != 0) {
        if (IO16(0x3ccc2) < IO16(0x3ccc0)) {
          uVar1 = FUN_000d52b4();
        }
        else {
          IO8(0x3cbb7) = IO8(0x3cbb7) | 8;
          rotate_short_array_in_place((short *)(IO32(0x3cc88)));
          rotate_short_array_in_place((short *)(IO32(0x3cc8c)));
        }
      }
    }
    else {
      uVar1 = FUN_000d52b4();
    }
  }
  return uVar1;
}
