/* @k10d sdfs_locked_init_mutex @ 0x10480cb8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool sdfs_locked_init_mutex(int param_1)

{
  int iVar1;
  
  iVar1 = forward_three_args_to_helper_10459d64((char *)(param_1 + 0xc),1,0x1f);
  return 0 < iVar1;
}
