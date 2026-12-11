/* @k10d write_three_values_to_object @ 0x104f437c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_three_values_to_object(int param_1,uint16_t *param_2)

{
  FUN_1044db3c((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(*param_2));
  FUN_1044db4c((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(param_2[1]));
  FUN_1044db5c((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(param_2[2]));
  return;
}
