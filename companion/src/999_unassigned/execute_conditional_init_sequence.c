/* @k10d execute_conditional_init_sequence @ 0x000f030e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Runs a sequence of initialization calls if specific bits in DAT_0003c066 and
 *   DAT_0003c395 are set.
 * summary:
 *   Checks bit 0 of DAT_0003c066, ensures bit 1 is clear, and verifies bit 5 of
 *   DAT_0003c395 is clear. If conditions are met, sets DAT_0003c085 to 3 and calls a series
 *   of functions (FUN_000d602c through call_d5afc_with_0x59) with conditional branches
 *   based on DAT_0003c1ed and DAT_0003c391. Finally calls me_write_db
 *   and cc_busy_wait_on_mode_flag(200), then resets DAT_0003c085 to 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void execute_conditional_init_sequence(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    IO8(0x3c085) = 3;
    cc_toggle_bit_and_dispatch_e();
    cc_toggle_bit_and_dispatch_f();
    cc_call_d5afc_with_0x52();
    cc_toggle_bit_and_dispatch_b();
    cc_call_d5afc_with_0x48();
    cc_call_d5afc_with_0x53();
    cc_call_d5afc_with_0x59();
    if ((IO8(0x3c1ed) & 1) != 0) {
      IO8(0x3c1ed) = IO8(0x3c1ed) & 0xfe;
      cc_toggle_bit_and_dispatch_a();
    }
    if ((BITS8(0x3c391).b1 != 0)) {
      cc_call_d5afc_with_0x4d();
      cc_call_d5afc_with_0x4f();
      cc_call_d5afc_with_0x54();
      cc_call_d5afc_with_0x51();
    }
    cc_toggle_bit_and_dispatch_d();
    me_write_db();
    cc_busy_wait_on_mode_flag(200);
  }
  IO8(0x3c085) = 0;
  return;
}
