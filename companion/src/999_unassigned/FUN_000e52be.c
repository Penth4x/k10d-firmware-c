/* @k10d FUN_000e52be @ 0x000e52be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e52be(void)

{
  BITS8(0x3c020).b7 = 1;
  clear_multiple_status_flags();
  clear_bit7_and_call_helper();
  lens_handle_flag_80_event();
  lens_clear_flag_both_bits();
  reset_state_flags_and_call_initializers_000cd9de();
  clear_flag_bit_and_counter();
  clear_bit_5_of_0x3c021_000e3aac();
  clear_three_status_bits();
  write_byte_to_ram_and_call_two_routines(0xb,1);
  write_masked_field_and_call_two_routines(0xf,0);
  IO8(0x3c020) = IO8(0x3c020) & 0x7f;
  return;
}
