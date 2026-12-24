/* @k10d check_and_run_state_transitions_000f0174 @ 0x000f0174
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Evaluates specific bit flags in global state variables and conditionally invokes a
 *   series of transition handler functions.
 * summary:
 *   The function checks if bit 0 is set and bit 1 is clear in DAT_0003c066, and if bit 5 is
 *   clear in DAT_0003c395. If these conditions are met, it calls three base functions
 *   (call_subroutine_with_0x40, FUN_000d5fbe, call_subroutine_with_arg_0x42) and then
 *   performs additional conditional actions based on bits in DAT_0003c038, DAT_0003c02f,
 *   and DAT_0003c391. It clears bit 6 of DAT_0003c038 before calling FUN_000d60e0 if that
 *   bit was set.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void check_and_run_state_transitions_000f0174(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    cc_call_subroutine_with_0x40();
    cc_toggle_bit_and_dispatch_a();
    cc_call_subroutine_with_arg_0x42();
    if ((IO8(0x3c038) & 0x40) != 0) {
      IO8(0x3c038) = IO8(0x3c038) & 0xbf;
      cc_toggle_bit_and_dispatch_i();
    }
    if ((BITS8(0x3c02f).b0 != 0)) {
      cc_toggle_bit_and_dispatch_c();
    }
    if ((BITS8(0x3c391).b1 != 0)) {
      cc_call_subroutine_with_arg_0x56();
      cc_call_d5afc_with_0x57();
      cc_call_d5afc_with_0x51();
    }
  }
  return;
}
