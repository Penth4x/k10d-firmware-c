/* @k10d store_result_and_check_zero_10480470 @ 0x10480470
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool store_result_and_check_zero_10480470(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = set_lens_update_state((void *)(param_2), (int)(param_3));
  *(int *)(param_1 + 4) = iVar1;
  return iVar1 == 0;
}
