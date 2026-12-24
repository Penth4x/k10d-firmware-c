/* @k10d dispatch_state_transition_000f01dc @ 0x000f01dc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Stores a parameter in a global and conditionally invokes a sequence of handler
 *   functions based on flag bits in control words.
 * summary:
 *   The function checks specific bit patterns in DAT_0003c066 and DAT_0003c395. If the
 *   conditions are met, it stores param_1 into DAT_0003c085 and calls a series of functions
 *   (call_subroutine_with_0x40 through call_d5afc_with_0x53). It then conditionally clears
 *   bit 6 of DAT_0003c038 and calls FUN_000d60e0, or calls FUN_000d5ff0 if bit 0 of
 *   DAT_0003c02f is set. Finally, it clears DAT_0003c085 to 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_state_transition_000f01dc(uint8_t param_1)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    IO8(0x3c085) = param_1;
    cc_call_subroutine_with_0x40();
    cc_toggle_bit_and_dispatch_a();
    cc_call_subroutine_with_arg_0x42();
    cc_call_d5afc_with_0x43();
    cc_call_subroutine_with_0x46();
    cc_call_d5afc_with_0x47();
    cc_call_d5afc_with_0x53();
    if ((BITS8(0x3c038).b6 != 0)) {
      BITS8(0x3c038).b6 = 0;
      cc_toggle_bit_and_dispatch_i();
    }
    if ((BITS8(0x3c02f).b0 != 0)) {
      cc_toggle_bit_and_dispatch_c();
    }
    if ((BITS8(0x3c391).b1 != 0)) {
      cc_call_d5afc_with_0x4d();
      cc_call_d5afc_with_0x4f();
      cc_call_d5afc_with_0x54();
      cc_call_subroutine_with_arg_0x56();
      cc_call_d5afc_with_0x57();
      cc_call_d5afc_with_0x51();
    }
  }
  IO8(0x3c085) = 0;
  return;
}
