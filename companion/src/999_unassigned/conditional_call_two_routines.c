/* @k10d conditional_call_two_routines @ 0x000ce5ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls lens_set_6_b6_1 if bit 4 of DAT_0003f285 is set, then
 *   always calls poll_status_and_set_flags.
 * summary:
 *   The function checks bit 4 (0x10) of the global DAT_0003f285. If set, it invokes
 *   lens_set_6_b6_1. It then unconditionally invokes
 *   poll_status_and_set_flags. No other side effects or data manipulations are visible in
 *   the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void conditional_call_two_routines(void)

{
  if ((BITS8(0x3f285).b4 != 0)) {
    lens_set_6_b6_1();
  }
  poll_status_and_set_flags();
  return;
}
