/* @k10d FUN_000ecc26 @ 0x000ecc26
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ecc26(void)

{
  undefined2 uVar1;
  
  copy_and_mask_four_bytes();
  FUN_000ed7b6();
  set_two_byte_state_pair_000ecd6c();
  FUN_000eaf7a();
  run_timed_polling_loop();
  clear_three_status_bits();
  IO8(0x3c00c) = IO8(0x3c00c) | 4;
  write_masked_field_and_call_two_routines(0xb,IO8(0x3c00c));
  IO8(0xd7) = 0x13;
  uVar1 = IO16(0xd4);
  IO16(0x3c1f0) = unsigned_divide(uVar1,0xfa);
  process_camera_state_update();
  process_pending_state_flags();
  clear_bit_in_dat_0003c00b();
  FUN_000d5642(0x14);
  FUN_000da752();
  call_e31d6_with_0x1b_and_low_nibble();
  IO8(0x3c4bf) = IO8(0x3c4bf) & 0xf7;
  wait_for_status_flag();
  clear_three_flag_bits();
  return;
}
