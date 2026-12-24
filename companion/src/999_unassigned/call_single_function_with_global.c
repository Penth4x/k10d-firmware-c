/* @k10d call_single_function_with_global @ 0x000ce572
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls af_safox_set_3c180_b3 passing the global DAT_0003ce40 as its sole argument.
 * summary:
 *   This function is a one-line wrapper that invokes af_safox_set_3c180_b3 with the value of
 *   DAT_0003ce40. No other operations, side effects, or state changes are visible in the
 *   pseudocode. The role of the callee and the global is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void call_single_function_with_global(void)

{
  af_safox_set_3c180_b3(IO16(0x3ce40));
  return;
}
