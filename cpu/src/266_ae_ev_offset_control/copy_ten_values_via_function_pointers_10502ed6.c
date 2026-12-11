/* @k10d copy_ten_values_via_function_pointers_10502ed6 @ 0x10502ed6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_ten_values_via_function_pointers_10502ed6(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  
  param_2 = param_2 + 0xc;
  uVar1 = FUN_10455f54((int *)(param_2));
  *param_3 = uVar1;
  uVar1 = FUN_10455f5c((int *)(param_2));
  param_3[1] = uVar1;
  uVar1 = FUN_10455f64((int *)(param_2));
  param_3[2] = uVar1;
  uVar1 = FUN_10455f6c((int *)(param_2));
  param_3[3] = uVar1;
  uVar1 = FUN_10455f74((int *)(param_2));
  param_3[4] = uVar1;
  uVar1 = FUN_10455f7c((int *)(param_2));
  param_3[5] = uVar1;
  uVar1 = FUN_10455f86((int *)(param_2));
  param_3[6] = uVar1;
  uVar1 = FUN_10455f90((int *)(param_2));
  param_3[7] = uVar1;
  uVar1 = FUN_10455f9a((int *)(param_2));
  param_3[8] = uVar1;
  uVar1 = FUN_10455fa4((int *)(param_2));
  param_3[9] = uVar1;
  return;
}
