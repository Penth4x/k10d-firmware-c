/* @k10d store_result_and_check_zero_10480402 @ 0x10480402
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool store_result_and_check_zero_10480402(int param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = lens_fw_update_step_1053f500((void *)(param_2));
  *(int *)(param_1 + 4) = iVar1;
  return iVar1 == 0;
}
