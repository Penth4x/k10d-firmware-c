/* @k10d write_three_values_to_target_104ebeaa @ 0x104ebeaa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_b2y_lut_driver.h"

void write_three_values_to_target_104ebeaa(cls_105c29b0 *param_1,int param_2,int *param_3)

{
  prime_b2y_lut_set_reg_0900((uint32_t)(param_1->field_0x8), (int)(*(uint8_t *)(*param_3 + param_2)));
  prime_b2y_lut_set_reg_0900_2((uint32_t)(param_1->field_0x8), (int)(*(uint8_t *)(param_3[1] + param_2)));
  prime_b2y_lut_set_reg_0900_3((uint32_t)(param_1->field_0x8), (ushort *)(*(uint32_t *)(param_3[2] + param_2 * 4)));
  return;
}
