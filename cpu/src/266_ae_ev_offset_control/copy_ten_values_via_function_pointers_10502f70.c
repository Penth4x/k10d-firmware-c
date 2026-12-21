/* @k10d copy_ten_values_via_function_pointers_10502f70 @ 0x10502f70
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void copy_ten_values_via_function_pointers_10502f70(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  
  param_2 = param_2 + 0xc;
  uVar1 = prime_ccd_ch_reg_1b0_5fae((int *)(param_2));
  *param_3 = uVar1;
  uVar1 = prime_ccd_ch_reg_1b4_5fb8((int *)(param_2));
  param_3[1] = uVar1;
  uVar1 = prime_ccd_ch_reg_1b8_5fc2((int *)(param_2));
  param_3[2] = uVar1;
  uVar1 = prime_ccd_ch_reg_1bc_5fcc((int *)(param_2));
  param_3[3] = uVar1;
  uVar1 = prime_ccd_ch_reg_1c0_5fd6((int *)(param_2));
  param_3[4] = uVar1;
  uVar1 = prime_ccd_ch_reg_1c4_5fe0((int *)(param_2));
  param_3[5] = uVar1;
  uVar1 = prime_ccd_ch_reg_1c8_5fea((int *)(param_2));
  param_3[6] = uVar1;
  uVar1 = prime_ccd_ch_reg_1cc_5ff4((int *)(param_2));
  param_3[7] = uVar1;
  uVar1 = prime_ccd_ch_reg_1d0_5ffe((int *)(param_2));
  param_3[8] = uVar1;
  uVar1 = prime_ccd_ch_reg_1d4_6008((int *)(param_2));
  param_3[9] = uVar1;
  return;
}
