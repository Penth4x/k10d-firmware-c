/* @k10d copy_ten_values_via_function_pointers_10502ed6 @ 0x10502ed6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void copy_ten_values_via_function_pointers_10502ed6(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  
  param_2 = param_2 + 0xc;
  uVar1 = prime_ccd_ch_reg_9c_5f54((int *)(param_2));
  *param_3 = uVar1;
  uVar1 = prime_ccd_ch_reg_a0_5f5c((int *)(param_2));
  param_3[1] = uVar1;
  uVar1 = prime_ccd_ch_reg_a4_5f64((int *)(param_2));
  param_3[2] = uVar1;
  uVar1 = prime_ccd_ch_reg_a8_5f6c((int *)(param_2));
  param_3[3] = uVar1;
  uVar1 = prime_ccd_ch_reg_ac_5f74((int *)(param_2));
  param_3[4] = uVar1;
  uVar1 = prime_ccd_ch_reg_15c_5f7c((int *)(param_2));
  param_3[5] = uVar1;
  uVar1 = prime_ccd_ch_reg_160_5f86((int *)(param_2));
  param_3[6] = uVar1;
  uVar1 = prime_ccd_ch_reg_164_5f90((int *)(param_2));
  param_3[7] = uVar1;
  uVar1 = prime_ccd_ch_reg_168_5f9a((int *)(param_2));
  param_3[8] = uVar1;
  uVar1 = prime_ccd_ch_reg_16c_5fa4((int *)(param_2));
  param_3[9] = uVar1;
  return;
}
