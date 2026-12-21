/* @k10d write_parameter_block_to_mmio @ 0x10502484
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Writes a 16-word parameter block to a device via a series of MMIO register writes.
 * summary:
 *   The function takes a base address (param_2 + 4) and a pointer to a 16-word array
 *   (param_3). It iterates through the array, calling a sequence of 16 distinct functions
 *   (0x104550ca through 0x104554f0) to write each word to a specific register offset. One
 *   call (0x10455192) takes three words from the array as arguments. The specific device
 *   and register map are not identified in the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void write_parameter_block_to_mmio(uint32_t param_1,int param_2,uint16_t *param_3)

{
  uint16_t uVar1;
  uint16_t uVar2;
  uint16_t uVar3;
  
  param_2 = param_2 + 4;
  prime_ccd_ch_reg_12_50ca((int *)(param_2), (ushort)(*param_3));
  prime_ccd_ch_reg_10_50e8((int *)(param_2), (ushort)(param_3[1]));
  prime_ccd_ch_reg_16_5106((int *)(param_2), (ushort)(param_3[2]));
  prime_ccd_ch_reg_14_5120((int *)(param_2), (ushort)(param_3[3]));
  prime_ccd_ch_reg_18_513a((int *)(param_2), (ushort)(param_3[4]));
  prime_ccd_ch_reg_18_5164((int *)(param_2), (short)(param_3[5]));
  prime_ccd_ch_reg_1e0_5200((int *)(param_2), (ushort)(param_3[6]));
  prime_ccd_ch_reg_1e0_522e((int *)(param_2), (short)(param_3[7]));
  prime_ccd_ch_reg_1e2_5260((int *)(param_2), (ushort)(param_3[8]));
  prime_ccd_ch_reg_1e2_528e((int *)(param_2), (short)(param_3[9]));
  uVar1 = param_3[10];
  uVar2 = param_3[0xb];
  uVar3 = param_3[0xc];
  prime_ccd_ch_reg_1a_5192((int *)(param_2), (uint)(uVar1), (uint)(uVar2), (uint)(uVar3), (ushort)(param_3[0xd]));   /* stack arg: stock stores it at @(r15+2, halfword at +0x1a) */
  prime_ccd_ch_reg_38_54c6((int *)(param_2), (ushort)(param_3[0xe]));
  prime_ccd_ch_reg_3a_54d4((int *)(param_2), (ushort)(param_3[0xf]));
  prime_ccd_ch_reg_3c_54e2((int *)(param_2), (ushort)(param_3[0x10]));
  prime_ccd_ch_reg_3e_54f0((int *)(param_2), (ushort)(param_3[0x11]));
  return;
}
