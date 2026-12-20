/* @k10d sdfs_driver_rename @ 0x1047fd1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool sdfs_driver_rename(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = process_two_buffer_transfer((uint32_t)(param_2), (uint32_t)(param_3));
  *(int *)(param_1 + 4) = iVar1;
  return iVar1 == 0;
}
