/* @k10d sdfs_driver_readdir @ 0x104800da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool sdfs_driver_readdir(int param_1,uint32_t param_2,void *param_3)

{
  int iVar1;
  
  iVar1 = validate_and_dispatch_update_request((uint32_t)(param_2), (int)(param_3));
  *(int *)(param_1 + 4) = iVar1;
  return iVar1 == 0;
}
