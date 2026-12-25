/* @k10d configure_three_object_regions @ 0x103a843a
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 046_menu_display_control (unit names are model-proposed)
 * purpose:
 *   Computes geometry for three local region descriptors and writes them to three objects
 *   via virtual calls.
 * summary:
 *   The function builds three local descriptor structures using helpers
 *   (alloc_two_word_pair_1045c3dc, alloc_two_word_pair_1045bc2e) and computes their
 *   positions/sizes from fields at param_1+0x110..0x11a and fixed constants. It then writes
 *   each descriptor to the objects at param_1+0xb0, +0xb4, and +0xb8 via virtual calls,
 *   toggles their state (0 then 1), and releases the local descriptors. No display-specific
 *   evidence is present in the code or callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_rect.h"
#include "runtime_lib_ops.h"
#include "imaging_ctx_ops.h"

void configure_three_object_regions(void *param_1)

{
  short sVar1;
  uint32_t *puVar2;
  uint32_t *puVar3;
  int iVar4;
  uint32_t *puVar5;
  uint uVar6;
  uint32_t uVar7;
  int iVar8;
  uint32_t uVar9;
  uint uVar10;
  int iVar11;
  uint32_t *puVar12;
  int iVar13;
  int iStack_3c;
  uint32_t local_38[2];   /* a two-word pair: stock's next slot is its second word */
  struct {   /* stock frame layout: SP-0x34 .. SP-0x8 (0x2c bytes) */
    uint32_t uStack_34;  /* +0x00 */
    uint8_t local_30[4];  /* +0x04 */
    uint32_t auStack_2c[9];  /* +0x08 */
  } _cfg_34;
  
  iVar11 = *(int *)(*(int *)((int)param_1 + 0xb4) + 0xc);
  (((vtbl_entry*)(iVar11))[1].fn)(*(int *)((int)param_1 + 0xb4) + (int)*(short *)(iVar11 + 8),0);
  iVar11 = *(int *)(*(int *)((int)param_1 + 0xb0) + 0xc);
  (((vtbl_entry*)(iVar11))[1].fn)(*(int *)((int)param_1 + 0xb0) + (int)*(short *)(iVar11 + 8),0);
  iVar11 = *(int *)(*(int *)((int)param_1 + 0xb8) + 0xc);
  (((vtbl_entry*)(iVar11))[1].fn)(*(int *)((int)param_1 + 0xb8) + (int)*(short *)(iVar11 + 8),0);
  puVar5 = _cfg_34.auStack_2c + 1;
  gui_size_new((GuiSize *)(void *)puVar5, 0, 0);
  puVar12 = _cfg_34.auStack_2c + 3;
  gui_size_new((GuiSize *)(void *)puVar12, (int)((uint)*(ushort *)((int)param_1 + 0x114) * 0x280) >> 8, (int)((uint)*(ushort *)((int)param_1 + 0x114) * 0x1e0) >> 8);
  puVar2 = _cfg_34.auStack_2c + 5;
  gui_point_new((GuiPoint *)(void *)puVar2, 0, 0);
  puVar3 = _cfg_34.auStack_2c + 7;
  gui_point_new((GuiPoint *)(void *)puVar3, 0, 0);
  uVar6 = rt_negate_signed_integer((uint)*(ushort *)((int)param_1 + 0x118));
  uVar7 = compute_float_division(uVar6,0x3c088889);
  uVar6 = rt_negate_signed_integer((uint)*(ushort *)((int)param_1 + 0x11a));
  uVar6 = compare_version_fields(uVar6,uVar7);
  iVar11 = count_leading_zeros(uVar6);
  uVar6 = iVar11 + 1U & 0xfffffffe;
  gui_point_set_x((GuiPoint *)(void *)puVar2, 0x20);
  gui_point_set_y((GuiPoint *)(void *)puVar2, 0x1c8 - uVar6);
  gui_size_set_width((GuiSize *)(void *)puVar5, 0x78);
  gui_size_set_height((GuiSize *)(void *)puVar5, uVar6);
  imaging_ctx_call_helper_and_set_flag((int *)(*(uint32_t *)((int)param_1 + 0xb4)),(uint16_t)(2));
  iVar8 = *(int *)((int)param_1 + 0xb4);
  iVar4 = *(int *)(iVar8 + 0xc);
  sVar1 = *(short *)(iVar4 + 0x10);
  iVar11 = 8;
  do {
    iVar13 = iVar11 + -4;
    *(uint32_t *)((uint8_t *)local_38 + iVar11 + -4) = *(uint32_t *)((int)_cfg_34.auStack_2c + iVar11 + 0x10);
    iVar11 = iVar13;
  } while (iVar13 != 0);
  (((vtbl_entry*)(iVar4))[2].fn)(iVar8 + sVar1,local_38);
  gui_point_delete((GuiPoint *)(void *)local_38, 2);
  uVar9 = *(uint32_t *)((int)param_1 + 0xb4);
  iVar11 = 8;
  do {
    iVar4 = iVar11 + -4;
    *(uint32_t *)((int)&_cfg_34.uStack_34 + iVar11) = *(uint32_t *)((int)_cfg_34.auStack_2c + iVar11);
    iVar11 = iVar4;
  } while (iVar4 != 0);
  gui_rect_set_size((GuiRect *)(void *)((uVar9)),(uint32_t *)(_cfg_34.local_30));
  gui_size_delete((GuiSize *)(void *)_cfg_34.local_30, 2);
  iVar8 = *(int *)((int)param_1 + 0xb0);
  iVar4 = *(int *)(iVar8 + 0xc);
  sVar1 = *(short *)(iVar4 + 0x10);
  iVar11 = 8;
  do {
    iVar13 = iVar11 + -4;
    *(uint32_t *)((uint8_t *)local_38 + iVar11 + -4) = *(uint32_t *)((int)_cfg_34.auStack_2c + iVar11 + 0x10);
    iVar11 = iVar13;
  } while (iVar13 != 0);
  (((vtbl_entry*)(iVar4))[2].fn)(iVar8 + sVar1,local_38);
  gui_point_delete((GuiPoint *)(void *)local_38, 2);
  uVar9 = *(uint32_t *)((int)param_1 + 0xb0);
  iVar11 = 8;
  do {
    iVar4 = iVar11 + -4;
    *(uint32_t *)((int)&_cfg_34.uStack_34 + iVar11) = *(uint32_t *)((int)_cfg_34.auStack_2c + iVar11);
    iVar11 = iVar4;
  } while (iVar4 != 0);
  gui_rect_set_size((GuiRect *)(void *)((uVar9)),(uint32_t *)(_cfg_34.local_30));
  gui_size_delete((GuiSize *)(void *)_cfg_34.local_30, 2);
  uVar6 = gui_size_get_width((const GuiSize *)(const void *)puVar12);
  iVar11 = compute_log2_index(uVar6);
  uVar6 = compare_version_fields(iVar11,uVar7);
  uVar6 = count_leading_zeros(uVar6);
  uVar10 = gui_size_get_height((const GuiSize *)(const void *)puVar12);
  iVar11 = compute_log2_index(uVar10);
  uVar10 = compare_version_fields(iVar11,uVar7);
  iVar11 = count_leading_zeros(uVar10);
  gui_size_set_width((GuiSize *)(void *)puVar12, uVar6);
  gui_size_set_height((GuiSize *)(void *)puVar12, iVar11 + 1U & 0xfffffffe);
  uVar10 = rt_negate_signed_integer((uint)*(ushort *)((int)param_1 + 0x110));
  uVar10 = compare_version_fields(uVar10,uVar7);
  iVar4 = count_leading_zeros(uVar10);
  iVar8 = gui_point_get_x((const GuiPoint *)(const void *)puVar2);
  uVar10 = rt_negate_signed_integer((uint)*(ushort *)((int)param_1 + 0x112));
  uVar10 = compare_version_fields(uVar10,uVar7);
  iStack_3c = count_leading_zeros(uVar10);
  iVar13 = gui_point_get_y((const GuiPoint *)(const void *)puVar2);
  uVar10 = iVar13 + 1 + iStack_3c;
  gui_point_set_x((GuiPoint *)(void *)puVar3, (iVar4 + iVar8) - (uVar6 >> 1));
  gui_point_set_y((GuiPoint *)(void *)puVar3, (uVar10 & 0xfffffffe) - (iVar11 + 1U >> 1));
  imaging_ctx_call_helper_and_set_flag((int *)(*(uint32_t *)((int)param_1 + 0xb8)),(uint16_t)(4));
  iVar8 = *(int *)((int)param_1 + 0xb8);
  iVar4 = *(int *)(iVar8 + 0xc);
  sVar1 = *(short *)(iVar4 + 0x10);
  iVar11 = 8;
  do {
    iVar13 = iVar11 + -4;
    *(uint32_t *)((uint8_t *)local_38 + iVar11 + -4) = *(uint32_t *)((int)_cfg_34.auStack_2c + iVar11 + 0x18);
    iVar11 = iVar13;
  } while (iVar13 != 0);
  (((vtbl_entry*)(iVar4))[2].fn)(iVar8 + sVar1,local_38);
  gui_point_delete((GuiPoint *)(void *)local_38, 2);
  uVar7 = *(uint32_t *)((int)param_1 + 0xb8);
  iVar11 = 8;
  do {
    iVar4 = iVar11 + -4;
    *(uint32_t *)((int)&_cfg_34.uStack_34 + iVar11) = *(uint32_t *)((int)_cfg_34.auStack_2c + iVar11 + 8);
    iVar11 = iVar4;
  } while (iVar4 != 0);
  gui_rect_set_size((GuiRect *)(void *)((uVar7)),(uint32_t *)(_cfg_34.local_30));
  gui_size_delete((GuiSize *)(void *)_cfg_34.local_30, 2);
  iVar11 = *(int *)(*(int *)((int)param_1 + 0xb4) + 0xc);
  (((vtbl_entry*)(iVar11))[1].fn)(*(int *)((int)param_1 + 0xb4) + (int)*(short *)(iVar11 + 8),1);
  iVar11 = *(int *)(*(int *)((int)param_1 + 0xb0) + 0xc);
  (((vtbl_entry*)(iVar11))[1].fn)(*(int *)((int)param_1 + 0xb0) + (int)*(short *)(iVar11 + 8),1);
  iVar11 = *(int *)(*(int *)((int)param_1 + 0xb8) + 0xc);
  (((vtbl_entry*)(iVar11))[1].fn)(*(int *)((int)param_1 + 0xb8) + (int)*(short *)(iVar11 + 8),1);
  gui_point_delete((GuiPoint *)(void *)puVar3, 2);
  gui_point_delete((GuiPoint *)(void *)puVar2, 2);
  gui_size_delete((GuiSize *)(void *)puVar12, 2);
  gui_size_delete((GuiSize *)(void *)puVar5, 2);
  return;
}
