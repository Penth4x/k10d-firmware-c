/* @k10d call_two_functions_on_object_10484c9c @ 0x10484c9c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void call_two_functions_on_object_10484c9c(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  FUN_10428b2c((int)(param_1 + 0x14), (int)(param_2), (uint8_t)(param_3), (int)(param_4));
  FUN_10428b2c((int)(*(uint32_t *)(param_1 + 0xc)), (int)(param_2), (uint8_t)(param_3), (int)(param_4));
  return;
}
