/* @k10d call_with_offset_c_field_10477e7a @ 0x10477e7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_core_ops_c.h"

uint32_t call_with_offset_c_field_10477e7a(int param_1, uint32_t param_2, uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = execute_three_step_operation(*(uint32_t *)(param_1 + 0xc),(uint16_t *)(param_2),(int *)(param_3));
  return uVar1;
}
