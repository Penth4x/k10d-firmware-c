/* @k10d process_two_point_event @ 0x104caa7a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event containing two coordinate points, validating them and dispatching to
 *   a handler or fallback routine.
 * summary:
 *   The function extracts two 16-bit coordinate pairs from param_2 and param_3 using helper
 *   functions. It validates these points via test_two_mmio_writes. If valid, it dispatches
 *   the event to param_4 via compute_buffer_size_and_init. If invalid, it constructs a
 *   local event structure and dispatches it via a function pointer at 0x104c6026,
 *   potentially falling back to register_two_pointers_with_flags. It sets a status flag at
 *   param_1+0x219 based on the result.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

uint32_t process_two_point_event(int param_1,uint32_t *param_2,uint8_t *param_3,void *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  int iVar9;
  int iVar10;
  uint32_t *puVar11;
  void **ppuVar12;
  cls_105b9458 *pcStack_2d4;
  cls_105b9458 cStack_2ac;
  struct {   /* stock frame layout: the callee reads past auStack_98 */
    uint32_t auStack_98[4];
    uint16_t uStack_88;
    uint16_t uStack_86;
    uint16_t uStack_84;
    uint16_t uStack_82;
    uint16_t uStack_80;
    uint8_t pad_7e[2];
    uint32_t auStack_7c[4];
    uint16_t uStack_6c;
    uint16_t uStack_6a;
    uint16_t uStack_68;
    uint16_t uStack_66;
    uint16_t uStack_64;
  
  uint8_t tail_[2];
} _cfg_98;
  uint32_t auStack_60 [2];
  uint32_t auStack_58 [2];
  uint32_t auStack_50 [4];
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
  
  *(uint8_t *)(param_1 + 0x219) = 0;
  cls_105b9458_new(&cStack_2ac);
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)(param_3 + 0x2c));
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)(uintptr_t)(param_3 + 0x2c));
  uVar3 = gui_size_get_width((const GuiSize *)(const void *)param_2);
  uVar4 = gui_size_get_height((const GuiSize *)(const void *)param_2);
  uVar5 = negate_signed_integer(uVar3 & 0xffff);
  uVar6 = negate_signed_integer(uVar1 & 0xffff);
  uVar7 = compare_version_fields(uVar5,uVar6);
  uVar5 = negate_signed_integer(uVar4 & 0xffff);
  uVar6 = negate_signed_integer(uVar2 & 0xffff);
  uVar8 = compare_version_fields(uVar5,uVar6);
  iVar9 = test_two_mmio_writes(param_1,uVar7);
  iVar10 = test_two_mmio_writes(param_1,uVar8);
  if ((iVar9 == 0) || (pcStack_2d4 = (cls_105b9458 *)param_3, iVar10 == 0)) {
    gui_size_new((GuiSize *)(void *)auStack_60, uVar1 & 0xffff, uVar2 & 0xffff);
    gui_size_new((GuiSize *)(void *)auStack_58, uVar3 & 0xffff, uVar4 & 0xffff);
    compute_and_store_two_word_result((int)(auStack_50), (uint32_t)(param_1), (uint32_t *)(auStack_60), (uint32_t *)(auStack_58));
    iVar9 = compute_buffer_size_and_init(&cStack_2ac,auStack_50,2);
    if (iVar9 == 0) {
      if (cStack_2ac.field_0x10 == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
    }
    else {
      _cfg_40.uStack_30 = 0;
      _cfg_40.uStack_2e = 0;
      _cfg_40.uStack_2c = 0;
      _cfg_40.uStack_2a = 0;
      _cfg_40.uStack_28 = 0;
      _cfg_40.auStack_40[1] = *(uint32_t *)(param_3 + 0x20);
      _cfg_40.auStack_40[2] = *(uint32_t *)(param_3 + 0x24);
      _cfg_40.auStack_40[3] = *(uint32_t *)(param_3 + 0x28);
      _cfg_40.auStack_40[0] = *(uint32_t *)(param_3 + 0x1c);
      puVar11 = (uint32_t *)(param_3 + 0x2c);
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
      _cfg_40.uStack_2c = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
      _cfg_40.uStack_30 = (short)uVar7;
      uVar7 = gui_size_get_height((const GuiSize *)(const void *)puVar11);
      _cfg_40.uStack_2a = 0;
      _cfg_40.uStack_28 = 0;
      _cfg_40.uStack_14 = 0;
      _cfg_40.uStack_12 = 0;
      _cfg_40.uStack_10 = 0;
      _cfg_40.uStack_e = 0;
      _cfg_40.uStack_c = 0;
      _cfg_40.auStack_24[1] = cStack_2ac.field_0x20;
      _cfg_40.auStack_24[2] = cStack_2ac.field_0x24;
      _cfg_40.auStack_24[3] = cStack_2ac.field_0x28;
      _cfg_40.auStack_24[0] = cStack_2ac.field_0x1c;
      ppuVar12 = (void **)&cStack_2ac.field_0x2c;
      _cfg_40.uStack_2e = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_10 = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_14 = (short)uVar7;
      uVar7 = gui_size_get_height((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_e = 0;
      _cfg_40.uStack_c = 0;
      _cfg_40.uStack_12 = (short)uVar7;
      iVar9 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_40.auStack_40[0],&_cfg_40.auStack_24[0]);
      if (iVar9 != 0) {
        pcStack_2d4 = &cStack_2ac;
        gui_size_delete((GuiSize *)(void *)auStack_50, 2);
        gui_size_delete((GuiSize *)(void *)auStack_58, 2);
        gui_size_delete((GuiSize *)(void *)auStack_60, 2);
        goto code_r0x104cadf0;
      }
    }
    gui_size_delete((GuiSize *)(void *)auStack_50, 2);
    gui_size_delete((GuiSize *)(void *)auStack_58, 2);
    gui_size_delete((GuiSize *)(void *)auStack_60, 2);
  }
  else {
code_r0x104cadf0:
    iVar9 = compute_buffer_size_and_init(param_4,param_2,1);
    if (iVar9 != 0) {
      _cfg_98.uStack_88 = 0;
      _cfg_98.uStack_86 = 0;
      _cfg_98.uStack_84 = 0;
      _cfg_98.uStack_82 = 0;
      _cfg_98.uStack_80 = 0;
      _cfg_98.auStack_98[1] = pcStack_2d4->field_0x20;
      _cfg_98.auStack_98[2] = pcStack_2d4->field_0x24;
      _cfg_98.auStack_98[3] = pcStack_2d4->field_0x28;
      _cfg_98.auStack_98[0] = pcStack_2d4->field_0x1c;
      ppuVar12 = (void **)&pcStack_2d4->field_0x2c;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_98.uStack_84 = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_98.uStack_88 = (short)uVar7;
      uVar7 = gui_size_get_height((const GuiSize *)(const void *)ppuVar12);
      _cfg_98.uStack_82 = 0;
      _cfg_98.uStack_80 = 0;
      _cfg_98.uStack_6c = 0;
      _cfg_98.uStack_6a = 0;
      _cfg_98.uStack_68 = 0;
      _cfg_98.uStack_66 = 0;
      _cfg_98.uStack_64 = 0;
      _cfg_98.auStack_7c[1] = *(uint32_t *)((int)param_4 + 0x20);
      _cfg_98.auStack_7c[2] = *(uint32_t *)((int)param_4 + 0x24);
      _cfg_98.auStack_7c[3] = *(uint32_t *)((int)param_4 + 0x28);
      _cfg_98.auStack_7c[0] = 1;
      puVar11 = (uint32_t *)((int)param_4 + 0x2c);
      _cfg_98.uStack_86 = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
      _cfg_98.uStack_68 = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
      _cfg_98.uStack_6c = (short)uVar7;
      uVar7 = gui_size_get_height((const GuiSize *)(const void *)puVar11);
      _cfg_98.uStack_66 = 0;
      _cfg_98.uStack_64 = 0;
      _cfg_98.uStack_6a = (short)uVar7;
      uVar7 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_98.auStack_98[0],&_cfg_98.auStack_7c[0]);
      cls_105b9458_delete(&cStack_2ac,2);
      return uVar7;
    }
    if (*(int *)((int)param_4 + 0x10) == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
  }
  cls_105b9458_delete(&cStack_2ac,2);
  return 0;
}
