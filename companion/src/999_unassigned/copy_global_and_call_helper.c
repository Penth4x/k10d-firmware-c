/* @k10d copy_global_and_call_helper @ 0x000eca6c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls lens_set_0_b6 with argument 1 and copies DAT_0003c001 into DAT_0003c036.
 * summary:
 *   The function performs two operations: it invokes the callee lens_set_0_b6 with the
 *   constant 1, then assigns the value of global DAT_0003c001 to global DAT_0003c036. No
 *   other side effects or control flow are present. The roles of the globals and the callee
 *   are not determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void copy_global_and_call_helper(void)

{
  lens_set_0_b6(1);
  IO8(0x3c036) = IO8(0x3c001);
  return;
}
