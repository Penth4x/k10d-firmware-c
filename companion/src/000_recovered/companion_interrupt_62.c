/* @k10d companion_interrupt_62 @ 0x000cc1b6
 * Interrupt handler, vector 62.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_interrupt_62(void)
{
  __set_il(0x10);
  sm_compute_and_store_offset_delta();
  sm_process_state_transition_flags();
  adjust_value_with_threshold();
  if (!BITS8(0x3ce03).b2 && !BITS8(0x3ce05).b0) {
    sm_update_state_flags_and_counters();
    if (BITS8(0x3c391).b6) {
      BITS8(0x3ce80).b6 = 1;
    }
    else {
      BITS8(0x3ce80).b6 = 0;
    }
    if (!BITS8(0x3c33b).b3 && !BITS8(0x3ce80).b1) {
      evaluate_state_transition();
    }
    BITS8(0x3c1ec).b0 = 0;
    if (BITS8(0x3ce01).b0 &&
        (!BITS8(0x3cf0b).b3 || BITS8(0x3ce07).b0) &&
        sm_check_condition_and_dispatch() != 0 &&
        BITS8(0x3ce06).b0) {
      if (BITS8(0x3f280).b5) {
        BITS8(0x3cf0e).b5 = 1;
      }
      else {
        af_safox_set_3cf09_b3();
      }
    }
  }
}
