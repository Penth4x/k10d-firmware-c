/* @k10d sdfs_driver_raw_stat_handle @ 0x104804bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool sdfs_driver_raw_stat_handle(int param_1,uint32_t param_2,void *param_3)

{
  int iVar1;
  
  iVar1 = validate_and_copy_lens_object_fields((uint32_t)(param_2), (int)(param_3));
  *(int *)(param_1 + 4) = iVar1;
  return iVar1 == 0;
}
