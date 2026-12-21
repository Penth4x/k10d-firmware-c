/* @k10d apply_struct_fields_via_setters @ 0x10501fce
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Reads fields from a struct and passes them to a series of setter functions at
 *   0x10456xxx.
 * summary:
 *   The function extracts values from the struct pointed to by param_3, including specific
 *   mappings for fields at offsets 0xc and 8, and calls a sequence of functions in the
 *   0x10456xxx range. It passes 16-bit and 32-bit values from various struct offsets to
 *   these individual setter functions. The target of these setters is not identified in the
 *   provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void apply_struct_fields_via_setters(uint32_t param_1,uint32_t param_2,uint8_t *param_3)

{
  uint8_t uVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = *(int *)(param_3 + 0xc);
  if (iVar2 == 0) {
    uVar3 = 0;
LAB_10501ffc:
    prime_ccd_ch_reg_40_68a6((int *)(param_2), (short)(uVar3));
  }
  else {
    if (iVar2 == 1) {
      uVar3 = 1;
      goto LAB_10501ffc;
    }
    if (iVar2 == 2) {
      uVar3 = 2;
      goto LAB_10501ffc;
    }
    if (iVar2 == 3) {
      uVar3 = 3;
      goto LAB_10501ffc;
    }
  }
  iVar2 = *(int *)(param_3 + 8);
  if (iVar2 == 0) {
    uVar3 = 0;
  }
  else if (iVar2 == 4) {
    uVar3 = 4;
  }
  else if (iVar2 == 8) {
    uVar3 = 8;
  }
  else {
    if (iVar2 != 0xc) {
      uVar1 = *param_3;
      goto LAB_10502038;
    }
    uVar3 = 0xc;
  }
  prime_ccd_ch_reg_40_69e0((int *)(param_2), (ushort)(uVar3));
  uVar1 = *param_3;
LAB_10502038:
  prime_ccd_ch_reg_40_6860((int *)(param_2), (int)(uVar1));
  prime_ccd_ch_reg_40_68dc((int *)(param_2), (int)(param_3[1]));
  prime_ccd_ch_reg_40_691c((int *)(param_2), (int)(param_3[2]));
  prime_ccd_ch_reg_40_695c((int *)(param_2), (int)(param_3[3]));
  prime_ccd_ch_reg_40_699e((int *)(param_2), (int)(param_3[4]));
  prime_ccd_ch_reg_40_6a10((int *)(param_2), (int)(param_3[0x2c]));
  prime_ccd_ch_reg_42_6a52((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x12)));
  prime_ccd_ch_reg_44_6a70((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x10)));
  prime_ccd_ch_reg_48_6a8e((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x20)));
  prime_ccd_ch_reg_4c_6aae((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x16)));
  prime_ccd_ch_reg_4e_6acc((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x14)));
  prime_ccd_ch_reg_50_6aea((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x18)));
  prime_ccd_ch_reg_74_6b08((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x1c)));
  prime_ccd_ch_reg_54_6b24((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x2e)), (ushort)(*(uint16_t *)(param_3 + 0x30)));
  prime_ccd_ch_reg_56_6b64((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x32)), (ushort)(*(uint16_t *)(param_3 + 0x34)));
  prime_ccd_ch_reg_5a_6b96((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x36)), (ushort)(*(uint16_t *)(param_3 + 0x38)));
  prime_ccd_ch_reg_5c_6bd6((int *)(param_2), (uint32_t *)(param_3 + 0x3c), (uint32_t)(*(uint32_t *)(param_3 + 0x44)));
  prime_ccd_ch_reg_68_6c10((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x24)));
  prime_ccd_ch_reg_6c_6c30((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x28)));
  return;
}
