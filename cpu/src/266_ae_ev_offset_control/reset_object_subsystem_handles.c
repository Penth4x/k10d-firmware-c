/* @k10d reset_object_subsystem_handles @ 0x105030be
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Resets multiple handle fields within a struct by calling initialization and
 *   configuration routines on each.
 * summary:
 *   The function takes a struct pointer and a flags word. It iterates through fields at
 *   offsets 0x18 through 0x40, calling specific reset (0x10454290/0x1045460e),
 *   configuration (0x10454650/0x104546c0), and state-setting
 *   (0x104567be/0x10456d0a/0x10456cc8) functions on each handle. The flags (bits 0, 2, 5,
 *   3) determine the arguments passed to these configuration calls, effectively
 *   reinitializing the subsystem components stored in the struct.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void reset_object_subsystem_handles(int param_1,uint param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  
  bVar6 = (param_2 & 1) != 0;
  bVar7 = (param_2 & 0x20) != 0;
  bVar8 = (param_2 & 4) != 0;
  prime_ccd_dma_reg_c100((uint32_t)(*(uint32_t *)(param_1 + 0x18)), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x1c)), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x20)), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x24)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x1c)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x20)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x24)), (int)(0));
  uVar1 = *(uint32_t *)(param_1 + 0x1c);
  prime_ccd_ch_op_46c0((int *)(uVar1), (int)(0), (int)(0), (int)(0), (char)(0));   /* stack args: stock stores them at @(r15+3) */
  uVar1 = *(uint32_t *)(param_1 + 0x20);
  prime_ccd_ch_op_46c0((int *)(uVar1), (int)(bVar6), (int)(bVar7), (int)(0), (char)(0));   /* stack args: stock stores them at @(r15+3) */
  uVar1 = *(uint32_t *)(param_1 + 0x24);
  prime_ccd_ch_op_46c0((int *)(uVar1), (int)(bVar6), (int)(bVar7), (int)(0), (char)(0));   /* stack args: stock stores them at @(r15+3) */
  if (!bVar8) {
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x28)), (int)(bVar6), (int)(0));
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x2c)), (int)(bVar6), (int)(0));
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x30)), (int)(bVar6), (int)(0));
  }
  else {
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x28)), (int)(0), (int)(0));
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x2c)), (int)(0), (int)(0));
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x30)), (int)(0), (int)(0));
  }
  prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x34)), (int)(!bVar8 && bVar6), (int)(0));
  if (bVar8) {
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0x0));
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(0));
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(0));
    iVar2 = prime_ccd_ch_reg_20_6d36((int *)(*(uint32_t *)(param_1 + 0x38)));
    iVar3 = prime_ccd_ch_reg_20_6d36((int *)(*(uint32_t *)(param_1 + 0x3c)));
    iVar4 = prime_ccd_ch_reg_20_6d36((int *)(*(uint32_t *)(param_1 + 0x40)));
    bVar6 = iVar4 == 0 && (iVar3 == 0 && (iVar2 == 0 && bVar8));
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0));
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(bVar6));
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(bVar6));
  }
  else {
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0));
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(0));
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(0));
    bVar6 = false;
    if ((param_2 & 8) != 0) {
      iVar2 = prime_ccd_ch_reg_20_6cf4((int *)(*(uint32_t *)(param_1 + 0x38)));
      iVar3 = prime_ccd_ch_reg_20_6cf4((int *)(*(uint32_t *)(param_1 + 0x3c)));
      iVar4 = prime_ccd_ch_reg_20_6cf4((int *)(*(uint32_t *)(param_1 + 0x40)));
      bVar6 = iVar4 == 0 && (iVar3 == 0 && iVar2 == 0);
    }
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0));
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(bVar6));
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(bVar6));
  }
  return;
}
