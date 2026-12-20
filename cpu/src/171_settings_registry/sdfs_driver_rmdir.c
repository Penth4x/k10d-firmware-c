/* @k10d sdfs_driver_rmdir @ 0x1047fcfa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool sdfs_driver_rmdir(int param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = run_seven_step_state_sequence_10540d3c((uint32_t)(param_2));
  *(int *)(param_1 + 4) = iVar1;
  return iVar1 == 0;
}
