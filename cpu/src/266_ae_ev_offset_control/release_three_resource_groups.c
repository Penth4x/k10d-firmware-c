/* @k10d release_three_resource_groups @ 0x10503330
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void release_three_resource_groups(int param_1)

{
  prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0));
  prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(0));
  prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(0));
  prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0));
  prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(0));
  prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(0));
  prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x28)), (int)(0), (int)(0));
  prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x2c)), (int)(0), (int)(0));
  prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x30)), (int)(0), (int)(0));
  prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x34)), (int)(0), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x1c)), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x20)), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x24)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x1c)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x20)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x24)), (int)(0));
  prime_ccd_ch_op_4728((int *)(*(uint32_t *)(param_1 + 0x1c)));
  prime_ccd_ch_op_4728((int *)(*(uint32_t *)(param_1 + 0x20)));
  prime_ccd_ch_op_4728((int *)(*(uint32_t *)(param_1 + 0x24)));
  prime_ccd_dma_reg_c100((uint32_t)(*(uint32_t *)(param_1 + 0x18)), (int)(0));
  return;
}
