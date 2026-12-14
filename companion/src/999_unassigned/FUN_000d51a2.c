/* @k10d FUN_000d51a2 @ 0x000d51a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_000d51a2(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar2 = 1;
  update_two_pointer_pairs();
  accumulate_flag_based_offset();
  update_status_bits_from_flags();
  IO8(0x3cbb6) = IO8(0x3cb9b);
  if ((IO8(0x3cb9b) & 0x20) == 0) {
    uVar1 = sum_four_dat_words();
    IO16(0x3ccc0) = (undefined2)(uVar1 >> 1);
    if (((IO8(0x3ce00) & 0x40) == 0) || ('\0' < IO8(0x3cfc7))) {
      IO8(0x3cbd4) = IO8(0x3cbd4) & 0x7f;
    }
    compute_max_pair_diff();
    if (((IO8(0x3cbd4) & 2) != 0) || ((IO8(0x3cbd4) & 0x80) != 0)) {
      IO8(0x3cbd4) = IO8(0x3cbd4) & 0xfd;
      find_max_pairwise_diff_index();
      if ((int)((uint)IO16(0x3ccd8) - (uint)IO8(0x3f422)) < (int)(uint)IO16(0x3ccda)) {
        IO8(0x3ccd6) = IO8(0x3ccd7);
      }
    }
    clamp_and_store_byte_000d2730();
    uVar2 = 0;
  }
  return uVar2;
}
