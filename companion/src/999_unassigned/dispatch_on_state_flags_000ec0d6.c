/* @k10d dispatch_on_state_flags_000ec0d6 @ 0x000ec0d6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a state byte and conditionally calls one of three sub-functions based on flag
 *   bits.
 * summary:
 *   The function first checks if DAT_0003c46d is 1, 3, or 9. If so, it calls
 *   copy_global_and_call_helper. It then branches on bit 0 of DAT_0003c036 and various bits
 *   of DAT_0003c58b to either call execute_gated_state_sequence or FUN_000ec14a. The
 *   specific roles of the DAT globals and callees are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_on_state_flags_000ec0d6(void)

{
  if (((IO8(0x3c46d) == '\x01') || (IO8(0x3c46d) == '\x03')) || (IO8(0x3c46d) == '\t')) {
    copy_global_and_call_helper();
    if ((IO8(0x3c036) & 1) == 0) {
      if ((IO8(0x3c58b) & 0x40) == 0) {
        if ((((IO8(0x3c58b) & 2) != 0) && (IO8(0x3c564) < 0x81)) && ((IO8(0x3c58b) & 8) == 0)) {
          execute_gated_state_sequence();
        }
      }
      else if ((((IO8(0x3c589) & 1) == 0) || ((IO8(0x3c184) & 0x80) == 0)) ||
              ((IO8(0x3c1ed) & 0x10) == 0)) {
        FUN_000ec14a();
      }
    }
    else if (((IO8(0x3c58b) & 2) != 0) && ((IO8(0x3c58b) & 8) == 0)) {
      execute_gated_state_sequence();
    }
  }
  return;
}
