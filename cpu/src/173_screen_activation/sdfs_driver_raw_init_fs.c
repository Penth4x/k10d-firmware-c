/* @k10d sdfs_driver_raw_init_fs @ 0x104803ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool sdfs_driver_raw_init_fs(int param_1)

{
  int iVar1;
  
  iVar1 = call_function_at_0x1053e4f4();
  *(int *)(param_1 + 4) = iVar1;
  return iVar1 == 0;
}
