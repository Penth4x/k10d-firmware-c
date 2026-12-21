/* @k10d dispatch_ten_param_calls @ 0x104ef2a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_sensor_fe_driver.h"
#include "prime_b2y_lut_driver.h"

void dispatch_ten_param_calls(int param_1,uint16_t *param_2)

{
  prime_b2y_lut_set_reg_0140((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(*param_2));
  prime_b2y_lut_set_reg_0142((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[3]));
  prime_b2y_lut_set_reg_0144((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[1]));
  prime_b2y_lut_set_reg_0146((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[2]));
  prime_sensor_fe_set_reg_8102_2((uint32_t)(*(uint32_t *)(param_1 + 8)), (ushort)(0));
  prime_b2y_lut_set_reg_0100((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[4]), (int)(0));
  prime_b2y_lut_set_reg_0102((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[7]), (int)(0));
  prime_b2y_lut_set_reg_0104((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[5]), (int)(0));
  prime_b2y_lut_set_reg_0106((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[6]), (int)(0));
  return;
}
