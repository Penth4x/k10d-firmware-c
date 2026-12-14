/* @k10d call_d5afc_with_0x48 @ 0x000d600e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls toggle_bit_and_call_two_routines with the constant argument 0x48.
 * summary:
 *   This function is a one-line wrapper that invokes toggle_bit_and_call_two_routines with
 *   the immediate value 0x48. It has no other logic, local variables, or side effects
 *   beyond the call. The role of toggle_bit_and_call_two_routines is unknown, so the
 *   specific behavior cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void call_d5afc_with_0x48(void)

{
  toggle_bit_and_call_two_routines(0x48);
  return;
}
