/* @k10d settings_snap_load_all @ 0x1046c6f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the two input parameters and two fixed constants.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   settings_snap_load_range, appending the constant 0x214 as the third argument and 0 as the
 *   fourth. It performs no other operations or side effects. The specific role of the
 *   underlying helper is unknown as it is not named.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void settings_snap_load_all(uint32_t param_1,uint32_t param_2)

{
  settings_snap_load_range(param_1,param_2,0x214,0);
  return;
}
