/* @k10d call_single_helper_104b4dda @ 0x104b4dda
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 216_settings_validation (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with an unassigned register argument.
 * summary:
 *   This function is a one-line wrapper that invokes
 *   call_helper_with_struct_field_104b4fe0, passing the value in unaff_r8 as the first
 *   argument. No other operations, memory accesses, or state changes are visible in the
 *   pseudocode. The role of the callee is unknown, so the wrapper's specific purpose cannot
 *   be determined beyond forwarding the call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void call_single_helper_104b4dda(void)

{
  int caller_r8;
  int caller_r9;
  
  call_helper_with_struct_field_104b4fe0(caller_r8,(char *)(caller_r9));
  return;
}
