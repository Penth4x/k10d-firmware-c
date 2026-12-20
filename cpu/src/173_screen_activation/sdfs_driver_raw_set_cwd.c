/* @k10d sdfs_driver_raw_set_cwd @ 0x1048044a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool sdfs_driver_raw_set_cwd(int param_1,void *param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = write_buffer_to_device(param_2,param_3);
  *(int *)(param_1 + 4) = iVar1;
  return iVar1 == 0;
}
