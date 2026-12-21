/* @k10d read_ten_words_via_indirect_calls_1050300a @ 0x1050300a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void read_ten_words_via_indirect_calls_1050300a(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  
  param_2 = param_2 + 0xc;
  uVar1 = prime_ccd_ch_reg_b4_601a((int *)(param_2));
  *param_3 = uVar1;
  uVar1 = prime_ccd_ch_reg_b8_6022((int *)(param_2));
  param_3[1] = uVar1;
  uVar1 = prime_ccd_ch_reg_bc_602a((int *)(param_2));
  param_3[2] = uVar1;
  uVar1 = prime_ccd_ch_reg_c0_6032((int *)(param_2));
  param_3[3] = uVar1;
  uVar1 = prime_ccd_ch_reg_c4_603a((int *)(param_2));
  param_3[4] = uVar1;
  uVar1 = prime_ccd_ch_reg_174_6042((int *)(param_2));
  param_3[5] = uVar1;
  uVar1 = prime_ccd_ch_reg_178_604c((int *)(param_2));
  param_3[6] = uVar1;
  uVar1 = prime_ccd_ch_reg_17c_6056((int *)(param_2));
  param_3[7] = uVar1;
  uVar1 = prime_ccd_ch_reg_180_6060((int *)(param_2));
  param_3[8] = uVar1;
  uVar1 = prime_ccd_ch_reg_184_606a((int *)(param_2));
  param_3[9] = uVar1;
  return;
}
