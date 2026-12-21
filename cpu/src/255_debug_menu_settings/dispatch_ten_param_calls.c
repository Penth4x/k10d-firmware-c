/* @k10d dispatch_ten_param_calls @ 0x104ef2a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_sensor_fe_driver.h"

void dispatch_ten_param_calls(int param_1,uint16_t *param_2)

{
  FUN_1044e56a((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(*param_2));
  FUN_1044e57a((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[3]));
  FUN_1044e58a((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[1]));
  FUN_1044e59a((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[2]));
  prime_sensor_fe_set_reg_8102_2((uint32_t)(*(uint32_t *)(param_1 + 8)), (ushort)(0));
  FUN_1044e2aa((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[4]), (int)(0));
  FUN_1044e308((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[7]), (int)(0));
  FUN_1044e366((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[5]), (int)(0));
  FUN_1044e3c4((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[6]), (int)(0));
  return;
}
