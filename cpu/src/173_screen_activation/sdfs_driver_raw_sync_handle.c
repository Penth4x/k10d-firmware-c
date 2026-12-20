/* @k10d sdfs_driver_raw_sync_handle @ 0x1048051a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool sdfs_driver_raw_sync_handle(int param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = process_lens_update_entry((char *)(param_2));
  *(int *)(param_1 + 4) = iVar1;
  return iVar1 == 0;
}
