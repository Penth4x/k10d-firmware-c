/* @k10d sdfs_driver_raw_ioctl @ 0x104804e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t sdfs_driver_raw_ioctl(int param_1,uint32_t param_2,int param_3)

{
  int iVar1;
  uint32_t uVar2;
  int iStack_c;
  
  iStack_c = 0;
  iVar1 = write_data_block_to_device((uint32_t)(param_2), (uint)(param_3), (uint *)(&iStack_c));
  *(int *)(param_1 + 4) = iVar1;
  if ((iVar1 != 0) || (uVar2 = 1, param_3 != iStack_c)) {
    uVar2 = 0;
  }
  return uVar2;
}
