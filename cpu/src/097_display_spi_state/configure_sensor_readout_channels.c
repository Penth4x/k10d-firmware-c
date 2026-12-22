/* @k10d configure_sensor_readout_channels @ 0x10420934
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Configures four sensor readout channels with calculated offsets, gains, and timing
 *   parameters based on capture mode.
 * summary:
 *   The function calculates memory offsets using virtual calls for width/height and
 *   configures four channel handles (stored at param_1+0xd4..0xe0). It sets specific
 *   control values (0x8000/0x400 or 0xc000/0x600) via helper functions, applies gain/offset
 *   adjustments based on a mode flag, and writes final parameters from param_3 and param_4
 *   to the channels. Called during the capture sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_disp_state_ctrl.h"
#include "prime_ccd_dma_driver.h"

void configure_sensor_readout_channels(int param_1,int param_2,int *param_3,uint8_t *param_4,char param_5)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int *piVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = **(int **)(param_1 + 0x30);
  iVar8 = (((vtbl_entry*)(iVar8))[19].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[19].adj);
  iVar9 = **(int **)(param_1 + 0x30);
  iVar9 = (((vtbl_entry*)(iVar9))[26].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[26].adj);
  if (param_5 == '\0') {
    iVar7 = *param_3;
  }
  else {
    iVar7 = param_3[1];
  }
  iVar8 = playback_disp_align16((uint32_t)(param_1), (int)(iVar8 * iVar9 * 4 + iVar7));
  if (param_2 == 0) {
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)(param_1 + 0xec)), (ushort)(0x8000));
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)(param_1 + 0xf0)), (ushort)(0x8000));
    prime_ccd_ch_op_4692((int *)(*(uint32_t *)(param_1 + 0xec)), (ushort)(0));
    prime_ccd_ch_op_4692((int *)(*(uint32_t *)(param_1 + 0xf0)), (ushort)(0x400));
    iVar8 = **(int **)(param_1 + 0x30);
    iVar8 = (((vtbl_entry*)(iVar8))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[19].adj);
    uVar1 = playback_disp_align16((uint32_t)(param_1), (int)(iVar8 + iVar7));
    iVar8 = **(int **)(param_1 + 0x30);
    iVar8 = (((vtbl_entry*)(iVar8))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[19].adj);
    iVar9 = **(int **)(param_1 + 0x30);
    iVar9 = (((vtbl_entry*)(iVar9))[26].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[26].adj);
    uVar2 = playback_disp_align16((uint32_t)(param_1), (int)(iVar8 * (iVar9 * 4 + -3) + iVar7));
    iVar8 = **(int **)(param_1 + 0x30);
    iVar8 = (((vtbl_entry*)(iVar8))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[19].adj);
    iVar9 = **(int **)(param_1 + 0x30);
    iVar9 = (((vtbl_entry*)(iVar9))[26].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[26].adj);
    uVar3 = playback_disp_align16((uint32_t)(param_1), (int)(iVar8 * (iVar9 * 4 + -4) + iVar7));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xd4)), (uint)(iVar7));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xdc)), (uint)(uVar1));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xd8)), (uint)(uVar2));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xe0)), (uint)(uVar3));
    uVar2 = *(uint32_t *)(param_1 + 0xd4);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    uVar2 = *(uint32_t *)(param_1 + 0xdc);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    uVar2 = *(uint32_t *)(param_1 + 0xd8);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    uVar2 = *(uint32_t *)(param_1 + 0xe0);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    iVar8 = *(int *)(*(int *)(param_1 + 0x2c) + 4);
    iVar8 = (((vtbl_entry*)(iVar8))[38].fn)(*(int *)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar8))[38].adj);
    uVar1 = *(uint32_t *)(param_1 + 0xd4);
    piVar4 = *(int **)(param_1 + 0x30);
    if (iVar8 == 0) {
      sVar5 = (((vtbl_entry*)(*piVar4))[14].fn)((int)piVar4 + (int)((vtbl_entry*)(*piVar4))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar1 = *(uint32_t *)(param_1 + 0xdc);
      iVar8 = **(int **)(param_1 + 0x30);
      sVar5 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar2 = *(uint32_t *)(param_1 + 0xd8);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar1 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar2), (ushort)(uVar1));
      uVar1 = *(uint32_t *)(param_1 + 0xe0);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar6 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
    }
    else {
      uVar2 = (((vtbl_entry*)(*piVar4))[14].fn)((int)piVar4 + (int)((vtbl_entry*)(*piVar4))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(uVar2));
      uVar2 = *(uint32_t *)(param_1 + 0xdc);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar1 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar2), (ushort)(uVar1));
      uVar1 = *(uint32_t *)(param_1 + 0xd8);
      iVar8 = **(int **)(param_1 + 0x30);
      sVar5 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar1 = *(uint32_t *)(param_1 + 0xe0);
      iVar8 = **(int **)(param_1 + 0x30);
      iVar8 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
      uVar6 = iVar8 + 2U & 0xffff;
    }
  }
  else {
    if (param_2 != 1) {
      return;
    }
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)(param_1 + 0xec)), (ushort)(0xc000));
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)(param_1 + 0xf0)), (ushort)(0xc000));
    prime_ccd_ch_op_4692((int *)(*(uint32_t *)(param_1 + 0xec)), (ushort)(0x200));
    prime_ccd_ch_op_4692((int *)(*(uint32_t *)(param_1 + 0xf0)), (ushort)(0x600));
    iVar9 = **(int **)(param_1 + 0x30);
    iVar9 = (((vtbl_entry*)(iVar9))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[19].adj);
    uVar1 = playback_disp_align16((uint32_t)(param_1), (int)(iVar9 + iVar8));
    iVar9 = **(int **)(param_1 + 0x30);
    iVar9 = (((vtbl_entry*)(iVar9))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[19].adj);
    iVar7 = **(int **)(param_1 + 0x30);
    iVar7 = (((vtbl_entry*)(iVar7))[26].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar7))[26].adj);
    uVar2 = playback_disp_align16((uint32_t)(param_1), (int)(iVar9 * (iVar7 * 4 + -3) + iVar8));
    iVar9 = **(int **)(param_1 + 0x30);
    iVar9 = (((vtbl_entry*)(iVar9))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[19].adj);
    iVar7 = **(int **)(param_1 + 0x30);
    iVar7 = (((vtbl_entry*)(iVar7))[26].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar7))[26].adj);
    uVar3 = playback_disp_align16((uint32_t)(param_1), (int)(iVar9 * (iVar7 * 4 + -4) + iVar8));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xd4)), (uint)(iVar8));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xdc)), (uint)(uVar1));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xd8)), (uint)(uVar2));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xe0)), (uint)(uVar3));
    uVar2 = *(uint32_t *)(param_1 + 0xd4);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    uVar2 = *(uint32_t *)(param_1 + 0xdc);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    uVar1 = *(uint32_t *)(param_1 + 0xd8);
    iVar8 = **(int **)(param_1 + 0x30);
    sVar5 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar1), (ushort)(sVar5 + 2));
    uVar1 = *(uint32_t *)(param_1 + 0xe0);
    iVar8 = **(int **)(param_1 + 0x30);
    sVar5 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar1), (ushort)(sVar5 + 2));
    iVar8 = *(int *)(*(int *)(param_1 + 0x2c) + 4);
    iVar8 = (((vtbl_entry*)(iVar8))[38].fn)(*(int *)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar8))[38].adj);
    if (iVar8 == 0) {
      uVar1 = *(uint32_t *)(param_1 + 0xd4);
      iVar8 = **(int **)(param_1 + 0x30);
      sVar5 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar1 = *(uint32_t *)(param_1 + 0xdc);
      iVar8 = **(int **)(param_1 + 0x30);
      sVar5 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar2 = *(uint32_t *)(param_1 + 0xd8);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar1 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar2), (ushort)(uVar1));
      uVar1 = *(uint32_t *)(param_1 + 0xe0);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar6 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
    }
    else {
      uVar2 = *(uint32_t *)(param_1 + 0xd4);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar1 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar2), (ushort)(uVar1));
      uVar2 = *(uint32_t *)(param_1 + 0xdc);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar1 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar2), (ushort)(uVar1));
      uVar1 = *(uint32_t *)(param_1 + 0xd8);
      iVar8 = **(int **)(param_1 + 0x30);
      sVar5 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar1 = *(uint32_t *)(param_1 + 0xe0);
      iVar8 = **(int **)(param_1 + 0x30);
      iVar8 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      uVar6 = iVar8 + 2U & 0xffff;
    }
  }
  prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(uVar6));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)(param_1 + 0xd4)), (int)(*param_4));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)(param_1 + 0xd8)), (int)(*param_4));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)(param_1 + 0xdc)), (int)(*param_4));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)(param_1 + 0xe0)), (int)(*param_4));
  prime_ccd_ch_reg_68_6c10((int *)(*(uint32_t *)(param_1 + 0xd4)), (uint)(param_3[2]));
  prime_ccd_ch_reg_6c_6c30((int *)(*(uint32_t *)(param_1 + 0xd4)), (uint)(param_3[3]));
  prime_ccd_ch_reg_68_6c10((int *)(*(uint32_t *)(param_1 + 0xd8)), (uint)(param_3[2]));
  prime_ccd_ch_reg_6c_6c30((int *)(*(uint32_t *)(param_1 + 0xd8)), (uint)(param_3[3]));
  prime_ccd_ch_reg_68_6c10((int *)(*(uint32_t *)(param_1 + 0xdc)), (uint)(param_3[2]));
  prime_ccd_ch_reg_6c_6c30((int *)(*(uint32_t *)(param_1 + 0xdc)), (uint)(param_3[3]));
  return;
}
