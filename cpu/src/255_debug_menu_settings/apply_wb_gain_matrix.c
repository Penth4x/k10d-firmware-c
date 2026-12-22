/* @k10d apply_wb_gain_matrix @ 0x104ebfb8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Computes and applies 3x3 white balance gain coefficients to a sensor readout context.
 * summary:
 *   The function reads a 3x3 matrix of short integers from a pointer returned by
 *   get_or_init_sram_buffer_1052c5b8 and multiplies it against a 3-element input vector to
 *   produce 9 output values. It then applies a scaling factor from param_3 and writes the
 *   results to a context object via a series of calls to functions at 0x1044e67c and
 *   0x1044f626-0x1044ff84. The structure of the 3x3 matrix multiplication and the
 *   subsequent gain application strongly suggests white balance correction in the image
 *   pipeline.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_288.h"
#include "prime_b2y_lut_driver.h"

void apply_wb_gain_matrix(cls_105c29f8 *param_1,int param_2,int *param_3)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint32_t uVar8;
  int iVar9;
  uint32_t uVar10;
  uint32_t *puVar11;
  /* stock frame offsets 0x50..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_50[2];
    uint8_t pad_0_[28];
    short asStack_2c[9];
    short asStack_1a[9];
  } frame_;
  puVar11 = (uint32_t *)frame_.auStack_50;
  iVar4 = param_2 * 4;
  prime_b2y_lut_set_chroma_matrix((uint32_t)(param_1->field_0x8), (ushort *)(*(uint32_t *)(param_3[1] + iVar4)));
  prime_b2y_lut_set_ccm_ctrl((uint32_t)(param_1->field_0x8), (uint16_t)(0x100));
  iVar7 = *(int *)(*param_3 + iVar4);
  if (*(char *)(param_3 + 4) == '\0') {
    uVar6 = 0;
    do {
      uVar1 = uVar6 + 1 & 0xff;
      frame_.asStack_2c[uVar6] = *(short *)(uVar6 * 2 + iVar7);
      uVar6 = uVar1;
    } while (uVar1 < 9);
  }
  else {
    piVar3 = (int *)get_or_init_sram_buffer_1052c5b8();
    iVar9 = *piVar3;
    uVar6 = 0;
    do {
      uVar1 = uVar6 + 1 & 0xff;
      frame_.asStack_1a[uVar6] = *(short *)(uVar6 * 2 + iVar7);
      uVar6 = uVar1;
    } while (uVar1 < 9);
    uVar1 = 0;
    uVar6 = 0;
    do {
      uVar5 = 0;
      do {
        iVar7 = 0;
        uVar2 = 0;
        do {
          iVar7 = (int)*(short *)(iVar9 + uVar1 * 6 + uVar2 * 2) *
                  (int)frame_.asStack_1a[uVar5 + uVar2 * 3] + iVar7;
          uVar2 = uVar2 + 1 & 0xff;
        } while (uVar2 < 3);
        frame_.asStack_2c[uVar6] =
             (short)((int)(((uint)(iVar7 + -0x1000 >> 0xc) >> 0x13) + iVar7 + -0x1000) >> 0xd);
        uVar5 = uVar5 + 1 & 0xff;
        uVar6 = uVar6 + 1 & 0xff;
      } while (uVar5 < 3);
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 3);
    frame_.asStack_2c[0] = (-frame_.asStack_2c[1] - frame_.asStack_2c[2]) + 0x100;
    frame_.asStack_2c[4] = (-frame_.asStack_2c[3] - frame_.asStack_2c[5]) + 0x100;
    frame_.asStack_2c[8] = 0x100 - (frame_.asStack_2c[7] + frame_.asStack_2c[6]);
    prime_b2y_lut_set_ccm_matrix((uint32_t)(param_1->field_0x8), (ushort *)(frame_.asStack_2c));
  }
  uVar6 = 0;
  do {
    uVar1 = uVar6 + 1 & 0xff;
    frame_.asStack_2c[uVar6] =
         (short)((int)frame_.asStack_2c[uVar6] * (uint)*(ushort *)((int)param_3 + 0x12) >> 0xd);
    uVar6 = uVar1;
  } while (uVar1 < 9);
  prime_b2y_lut_set_ccm_matrix((uint32_t)(param_1->field_0x8), (ushort *)(frame_.asStack_2c));
  prime_b2y_lut_set_reg_0500((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(*(uint32_t *)(iVar4 + param_3[1])));
  iVar7 = param_1->field_0x8;
  prime_b2y_lut_set_reg_0520((uint32_t)(iVar7 + 0x11), (ushort)(0), (ushort)(0), (ushort)(0), (ushort)(0));   /* stack arg: stock stores it at @(r15+2, halfword) */
  iVar7 = param_1->field_0x8;
  prime_b2y_lut_set_reg_0528((uint32_t)(iVar7 + 0x11), (ushort)(0), (ushort)(0), (ushort)(0), (ushort)(0));   /* stack arg: stock stores it at @(r15+2, halfword) */
  iVar7 = param_1->field_0x8;
  prime_b2y_lut_set_reg_0530((uint32_t)(iVar7 + 0x11), (ushort)(0), (ushort)(0), (ushort)(0), (ushort)(0));   /* stack arg: stock stores it at @(r15+2, halfword) */
  iVar7 = param_1->field_0x8;
  prime_b2y_lut_set_reg_0538((uint32_t)(iVar7 + 0x11), (ushort)(0), (ushort)(0), (ushort)(0), (ushort)(0));
  iVar7 = param_1->field_0x8;
  *puVar11 = 0;
  puVar11[1] = 0;
  prime_b2y_lut_set_reg_0540((uint32_t)(iVar7 + 0x11), (int)(0), (int)(0), (int)(0), (uint)(*puVar11), (int)(puVar11[1]));
  iVar7 = param_1->field_0x8;
  *puVar11 = 0;
  puVar11[1] = 0;
  prime_b2y_lut_set_reg_0544((uint32_t)(iVar7 + 0x11), (int)(0), (int)(0), (int)(0), (uint)(*puVar11), (int)(puVar11[1]));
  iVar7 = param_1->field_0x8;
  *puVar11 = 0;
  puVar11[1] = 0;
  prime_b2y_lut_set_reg_0548((uint32_t)(iVar7 + 0x11), (int)(0), (int)(0), (int)(0), (uint)(*puVar11), (int)(puVar11[1]));
  iVar7 = param_1->field_0x8;
  *puVar11 = 0;
  puVar11[1] = 0;
  prime_b2y_lut_set_reg_054c((uint32_t)(iVar7 + 0x11), (int)(0), (int)(0), (int)(0), (uint)(*puVar11), (int)(puVar11[1]));
  uVar10 = *(uint32_t *)(*(int *)param_3[2] + iVar4);
  uVar8 = *(uint32_t *)(iVar4 + *(int *)param_3[3]);
  prime_b2y_lut_set_reg_0560((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0580((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_05a0((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_05c0((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_05e0((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0600((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0620((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0640((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0660((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0680((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_06a0((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_06c0((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  return;
}
