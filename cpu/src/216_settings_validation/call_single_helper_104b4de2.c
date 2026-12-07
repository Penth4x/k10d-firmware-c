/* @k10d call_single_helper_104b4de2 @ 0x104b4de2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 216_settings_validation (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with an unassigned register argument.
 * summary:
 *   The function consists solely of a call to call_helper_with_offset_5c_104b4ff2, passing
 *   the value in unaff_r8. No other operations, memory accesses, or state changes are
 *   visible in the pseudocode. The role of the callee is unknown, so the specific subsystem
 *   cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void call_single_helper_104b4de2(void)

{
  int caller_r8;
  int caller_r9;
  
  call_helper_with_offset_5c_104b4ff2(caller_r8,(byte *)(caller_r9));
  return;
}
