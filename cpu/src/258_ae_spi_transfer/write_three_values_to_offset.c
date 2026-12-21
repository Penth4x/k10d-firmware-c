/* @k10d write_three_values_to_offset @ 0x104f4338
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_sensor_fe_driver.h"

void write_three_values_to_offset(int param_1,uint16_t *param_2)

{
  prime_sensor_fe_set_reg_8320((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(*param_2));
  prime_sensor_fe_set_reg_8322((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(param_2[1]));
  prime_sensor_fe_set_reg_8324((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(param_2[2]));
  return;
}
