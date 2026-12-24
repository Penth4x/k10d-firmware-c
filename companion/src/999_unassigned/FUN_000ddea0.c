/* @k10d FUN_000ddea0 @ 0x000ddea0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ddea0(void)

{
  write_config_constants_and_call_helper();
  write_three_pair_values_to_dat_block();
  clear_flags_and_set_bits();
  FUN_000dd578();
  set_bit_1_and_5_in_three_flags();
  set_bit7_and_notify();
  afs_clear_state_block();
  afs_clear_six_word_globals();
  afs_clear_tenth_global_words();
  IO8(0x3c800) = 0;
  IO8(0x3c801) = 0;
  IO16(0x3c88e) = 0;
  IO8(0x3c804) = IO8(0x3c804) & 3;
  IO8(0x3f55e) = IO8(0x3f55e) & 0xcf;
  IO8(0x3f55f) = 0;
  IO8(0x3f54e) = 0;
  IO8(0x3c80f) = IO8(0x3c80f) & 0xcf;
  toggle_bit0_from_bit1();
  return;
}
