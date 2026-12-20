/* @k10d sdfs_locked_find_open_unlocked @ 0x10481596
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Stores param_4 into param_5, validates it via sd_dir_find_set_pattern and
 *   sdfs_driver_opendir, then calls sdfs_locked_match_dir_entry if checks
 *   pass.
 * summary:
 *   The function writes param_4 to the first element of the param_5 array. It then checks
 *   if the second element is zero and calls sd_dir_find_set_pattern with param_5 and
 *   param_3. If that returns non-zero, it calls sdfs_driver_opendir with a value
 *   from param_1+8, param_2, and param_5+1. If both conditions are met, it calls
 *   sdfs_locked_match_dir_entry with param_1 and param_5, returning its result.
 *   Otherwise, it returns 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"
#include "sdfs_locked.h"

uint32_t
sdfs_locked_find_open_unlocked(int param_1,void *param_2,char *param_3,uint32_t param_4,uint32_t *param_5)

{
  int iVar1;
  bool bVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  *param_5 = param_4;
  if (((param_5[1] == 0) && (iVar1 = sd_dir_find_set_pattern(param_5,param_3), iVar1 != 0)) &&
     (bVar2 = sdfs_driver_opendir((SdFsDriver *)(uintptr_t)(*(int *)(param_1 + 8)), param_2, param_5 + 1), bVar2)) {
    uVar3 = sdfs_locked_match_dir_entry((SdFsLocked *)(uintptr_t)(param_1), param_5);
  }
  return uVar3;
}
