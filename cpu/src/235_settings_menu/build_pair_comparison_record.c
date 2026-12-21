/* @k10d build_pair_comparison_record @ 0x104ca36e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 235_settings_menu (unit names are model-proposed)
 * purpose:
 *   Copies fields from two source objects into a local struct and calls a helper to process
 *   them.
 * summary:
 *   The function reads four 32-bit fields (offsets 0x1c-0x28) from two source objects
 *   (param_2 and param_3) and two 16-bit values derived from calls to
 *   return_first_word_1045c514/read_struct_field_at_offset_4 on offset 0x2c of each source.
 *   It assembles these into a local stack structure, writes two 16-bit values to offsets
 *   0x1d0 and 0x1d2 of param_1, and passes pointers to the local data and param_1 fields to
 *   compute_centered_range_bounds. The specific camera subsystem is not identifiable from
 *   the available callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

void build_pair_comparison_record(int param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int *piVar4;
  uint32_t auStack_68[1];
  struct {   /* stock frame layout: SP-0x44 .. SP-0x2a (0x1a bytes) */
    uint32_t auStack_44[4];
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
  
  uint8_t tail_[2];
} _cfg_44;
  struct {   /* stock frame layout: the callee reads past auStack_28 */
    uint32_t auStack_28[4];
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
  
  uint8_t tail_[5];
} _cfg_28;
  uint8_t uStack_9;
  uint16_t extraout_r4;
  
  piVar4 = (int *)auStack_68;
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)((int)param_2 + 0x2c));
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)((int)param_2 + 0x2c));
  uVar3 = gui_size_get_width((const GuiSize *)(const void *)(param_3 + 0x2c));
  extraout_r4 = (uint16_t)uVar3;
  uVar3 = gui_size_get_height((const GuiSize *)(const void *)(param_3 + 0x2c));
  _cfg_44.uStack_2e = 0;
  _cfg_44.uStack_2c = 0;
  _cfg_28.uStack_12 = 0;
  _cfg_28.uStack_10 = 0;
  _cfg_44.auStack_44[1] = *(uint32_t *)((int)param_2 + 0x20);
  _cfg_44.auStack_44[2] = *(uint32_t *)((int)param_2 + 0x24);
  _cfg_44.auStack_44[3] = *(uint32_t *)((int)param_2 + 0x28);
  _cfg_44.auStack_44[0] = *(uint32_t *)((int)param_2 + 0x1c);
  _cfg_44.uStack_34 = (uint16_t)uVar1;
  _cfg_44.uStack_32 = (uint16_t)uVar2;
  _cfg_28.auStack_28[1] = *(uint32_t *)(param_3 + 0x20);
  _cfg_28.auStack_28[2] = *(uint32_t *)(param_3 + 0x24);
  _cfg_28.auStack_28[3] = *(uint32_t *)(param_3 + 0x28);
  _cfg_28.auStack_28[0] = *(uint32_t *)(param_3 + 0x1c);
  *(uint16_t *)(param_1 + 0x1d0) = 0;
  *(uint16_t *)(param_1 + 0x1d2) = extraout_r4;
  _cfg_44.uStack_30 = _cfg_44.uStack_34;
  _cfg_28.uStack_18 = extraout_r4;
  _cfg_28.uStack_16 = (short)uVar3;
  _cfg_28.uStack_14 = extraout_r4;
  *piVar4 = param_1 + 0x1d6;
  compute_centered_range_bounds(&uStack_9,(int)&_cfg_44.auStack_44[0],(int)&_cfg_28.auStack_28[0],(short *)(param_1 + 0x1d4),(short *)*piVar4
              );
  return;
}
