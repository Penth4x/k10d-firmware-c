/* @k10d nv_settings_mgr_load_block0 @ 0x1048360c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void nv_settings_mgr_load_block0(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 8);
  (((vtbl_entry*)(iVar1))[7].fn)((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar1))[7].adj);
  return;
}
