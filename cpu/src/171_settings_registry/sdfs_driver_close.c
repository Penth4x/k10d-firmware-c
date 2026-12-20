/* @k10d sdfs_driver_close @ 0x1047fbda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool sdfs_driver_close(int param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = validate_and_dispatch_lens_state((uint32_t)(param_2));
  *(int *)(param_1 + 4) = iVar1;
  return iVar1 == 0;
}
