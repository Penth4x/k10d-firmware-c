/* @k10d cpucom_ring_is_key_released @ 0x10467416
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool cpucom_ring_is_key_released(int param_1,int param_2,byte param_3)

{
  return (*(byte *)(param_1 + *(int *)(param_1 + 0x18) * 9 + param_2) & param_3) != 0;
}
