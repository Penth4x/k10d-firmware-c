/* @k10d process_two_point_pair @ 0x104c9f18
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 235_settings_menu (unit names are model-proposed)
 * purpose:
 *   Processes two coordinate pairs from input structures, performing validation and state
 *   updates based on comparison results.
 * summary:
 *   The function extracts 16-bit coordinate pairs from param_2 and param_3 using helper
 *   functions. It compares these pairs via test_two_mmio_writes and branches into two main
 *   paths: one involving a calculation via compute_buffer_size_and_init and another
 *   involving a complex state update via build_and_send_command_packet_104ca462. It manages
 *   a temporary object (cls_105b9458) and updates fields in param_1 (offsets 0x214, 0x219)
 *   based on the outcome.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

uint32_t process_two_point_pair(int param_1,uint8_t *param_2,uint32_t *param_3,int param_4,int param_5)

{
  uint32_t *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  int iVar10;
  int iVar11;
  void **ppuVar12;
  cls_105b9458 *pcStack_294;
  struct {   /* stock frame layout: SP-0x274 .. SP-0x40 (0x234 bytes) */
    cls_105b9458 cStack_274;  /* +0x00 */
    uint32_t auStack_60[2];  /* +0x214 */
    uint32_t auStack_58[2];  /* +0x21c */
    uint32_t auStack_50[4];  /* +0x224 */
  
  uint8_t tail_[16];
} _cfg_274;
  struct {   /* stock frame layout: the callee reads past auStack_40 */
    uint32_t auStack_40[4];
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint8_t pad_26[2];
    uint32_t auStack_24[4];
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_40;
  
  cls_105b9458_new(&_cfg_274.cStack_274);
  puVar1 = (uint32_t *)(param_2 + 0x2c);
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
  uVar3 = gui_size_get_height((const GuiSize *)(const void *)puVar1);
  uVar4 = gui_size_get_width((const GuiSize *)(const void *)param_3);
  uVar5 = gui_size_get_height((const GuiSize *)(const void *)param_3);
  uVar6 = negate_signed_integer(uVar4 & 0xffff);
  uVar7 = negate_signed_integer(uVar2 & 0xffff);
  uVar8 = compare_version_fields(uVar6,uVar7);
  uVar6 = negate_signed_integer(uVar5 & 0xffff);
  uVar7 = negate_signed_integer(uVar3 & 0xffff);
  uVar9 = compare_version_fields(uVar6,uVar7);
  iVar10 = test_two_mmio_writes(param_1,uVar8);
  iVar11 = test_two_mmio_writes(param_1,uVar9);
  if ((iVar10 == 0) || (pcStack_294 = (cls_105b9458 *)param_2, iVar11 == 0)) {
    gui_size_new((GuiSize *)(void *)_cfg_274.auStack_60, uVar2 & 0xffff, uVar3 & 0xffff);
    gui_size_new((GuiSize *)(void *)_cfg_274.auStack_58, uVar4 & 0xffff, uVar5 & 0xffff);
    compute_and_store_two_word_result((int)(_cfg_274.auStack_50), (uint32_t)(param_1), (uint32_t *)(_cfg_274.auStack_60), (uint32_t *)(_cfg_274.auStack_58));
    iVar10 = compute_buffer_size_and_init(&_cfg_274.cStack_274,_cfg_274.auStack_50,param_5);
    if (iVar10 == 0) {
      if (_cfg_274.cStack_274.field_0x10 == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
    }
    else {
      _cfg_40.uStack_30 = 0;
      _cfg_40.uStack_2e = 0;
      _cfg_40.uStack_2c = 0;
      _cfg_40.uStack_2a = 0;
      _cfg_40.uStack_28 = 0;
      _cfg_40.auStack_40[1] = *(uint32_t *)(param_2 + 0x20);
      _cfg_40.auStack_40[2] = *(uint32_t *)(param_2 + 0x24);
      _cfg_40.auStack_40[3] = *(uint32_t *)(param_2 + 0x28);
      _cfg_40.auStack_40[0] = *(uint32_t *)(param_2 + 0x1c);
      uVar8 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
      _cfg_40.uStack_2c = (short)uVar8;
      uVar8 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
      _cfg_40.uStack_30 = (short)uVar8;
      uVar8 = gui_size_get_height((const GuiSize *)(const void *)puVar1);
      _cfg_40.uStack_2a = 0;
      _cfg_40.uStack_28 = 0;
      _cfg_40.uStack_14 = 0;
      _cfg_40.uStack_12 = 0;
      _cfg_40.uStack_10 = 0;
      _cfg_40.uStack_e = 0;
      _cfg_40.uStack_c = 0;
      _cfg_40.auStack_24[1] = _cfg_274.cStack_274.field_0x20;
      _cfg_40.auStack_24[2] = _cfg_274.cStack_274.field_0x24;
      _cfg_40.auStack_24[3] = _cfg_274.cStack_274.field_0x28;
      _cfg_40.auStack_24[0] = _cfg_274.cStack_274.field_0x1c;
      ppuVar12 = (void **)&_cfg_274.cStack_274.field_0x2c;
      _cfg_40.uStack_2e = (short)uVar8;
      uVar8 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_10 = (short)uVar8;
      uVar8 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_14 = (short)uVar8;
      uVar8 = gui_size_get_height((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_e = 0;
      _cfg_40.uStack_c = 0;
      _cfg_40.uStack_12 = (short)uVar8;
      iVar10 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_40.auStack_40[0],&_cfg_40.auStack_24[0]);
      if (iVar10 != 0) {
        pcStack_294 = &_cfg_274.cStack_274;
        gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_50, 2);
        gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_58, 2);
        gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_60, 2);
        goto code_r0x104ca2ce;
      }
      *(uint32_t *)(param_1 + 0x214) = 0;
    }
    gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_50, 2);
    gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_58, 2);
    gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_60, 2);
  }
  else {
code_r0x104ca2ce:
    iVar10 = compute_buffer_size_and_init((void *)param_4,param_3,param_5);
    if (iVar10 == 0) {
      uVar8 = 3;
      if (*(int *)(param_4 + 0x10) != 2) {
        uVar8 = 0;
      }
      *(uint32_t *)(param_1 + 0x214) = uVar8;
    }
    else {
      build_pair_comparison_record(param_1,param_2,param_4);
      iVar10 = build_and_send_command_packet_104ca462(param_1,(int)pcStack_294,param_4,1);
      if (iVar10 != 0) {
        cls_105b9458_delete(&_cfg_274.cStack_274,2);
        return 1;
      }
      *(uint32_t *)(param_1 + 0x214) = 0;
    }
  }
  cls_105b9458_delete(&_cfg_274.cStack_274,2);
  return 0;
}
