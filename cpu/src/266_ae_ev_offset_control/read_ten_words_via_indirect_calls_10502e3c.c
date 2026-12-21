/* @k10d read_ten_words_via_indirect_calls_10502e3c @ 0x10502e3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void read_ten_words_via_indirect_calls_10502e3c(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  
  param_2 = param_2 + 0xc;
  uVar1 = prime_ccd_ch_reg_88_5efa((int *)(param_2));
  *param_3 = uVar1;
  uVar1 = prime_ccd_ch_reg_8c_5f02((int *)(param_2));
  param_3[1] = uVar1;
  uVar1 = prime_ccd_ch_reg_90_5f0a((int *)(param_2));
  param_3[2] = uVar1;
  uVar1 = prime_ccd_ch_reg_94_5f12((int *)(param_2));
  param_3[3] = uVar1;
  uVar1 = prime_ccd_ch_reg_98_5f1a((int *)(param_2));
  param_3[4] = uVar1;
  uVar1 = prime_ccd_ch_reg_148_5f22((int *)(param_2));
  param_3[5] = uVar1;
  uVar1 = prime_ccd_ch_reg_14c_5f2c((int *)(param_2));
  param_3[6] = uVar1;
  uVar1 = prime_ccd_ch_reg_150_5f36((int *)(param_2));
  param_3[7] = uVar1;
  uVar1 = prime_ccd_ch_reg_154_5f40((int *)(param_2));
  param_3[8] = uVar1;
  uVar1 = prime_ccd_ch_reg_158_5f4a((int *)(param_2));
  param_3[9] = uVar1;
  return;
}
