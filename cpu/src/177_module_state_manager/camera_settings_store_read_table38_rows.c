/* @k10d camera_settings_store_read_table38_rows @ 0x10484dec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a function at 0x104284dc with the first argument plus 0x14.
 * summary:
 *   The function takes a single integer parameter and immediately invokes an indirect
 *   function pointer located at 0x104284dc. The argument passed to the callee is the input
 *   parameter incremented by 0x14. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void camera_settings_store_read_table38_rows(int param_1,int param_2,int param_3,int param_4)

{
  FUN_104284dc((int)(param_1 + 0x14),param_2,param_3,param_4);
  return;
}
