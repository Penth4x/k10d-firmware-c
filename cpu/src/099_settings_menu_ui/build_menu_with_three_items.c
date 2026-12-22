/* @k10d build_menu_with_three_items @ 0x10423750
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Executes a sequence of virtual method calls and helper functions on an object derived
 *   from cls_105956e0.
 * summary:
 *   The function retrieves a global pointer via get_or_create_singleton_object_104fb12e and
 *   accesses offset 0x74. It calls menu_item_register repeatedly to resolve an object
 *   pointer, then invokes virtual methods at offsets 0xc and 0xf4 of that object's vtable.
 *   It also calls gui_numeric_set_format with varying parameters and writes to local stack
 *   variables and the input parameter's memory. The specific camera subsystem is not
 *   identifiable from the provided callees or code structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "img_proc_subsys_mgr.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"
#include "shooting_sensor_cfg_ops.h"

uint32_t build_menu_with_three_items(cls_1059dd24 *param_1)

{
  short sVar1;
  vfn_menu_rect_t pcVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_28[8];
    uint8_t pad_0_[22];
    short sStack_a;
  } frame_;
  iVar3 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
  iVar3 = *(int *)(iVar3 + 0x74);
  frame_.sStack_a = 0;
  uVar4 = menu_item_register((int)param_1->field_0x0,0x1bf0009);
  uVar5 = get_setting_0xa0(iVar3);
  param_1->field_0x20 = (char)uVar5;
  frame_.sStack_a = (short)uVar5;
  gui_numeric_set_format((GuiNumeric *)(uVar4),(uint16_t *)(&frame_.sStack_a),(uint8_t)(1),(uint8_t)(0));
  uVar4 = menu_item_register((int)param_1->field_0x0,0x1bf000f);
  iVar3 = query_object_via_temp_buffer_104f2e7a(iVar3);
  frame_.sStack_a = (short)iVar3;
  if (iVar3 < 1) {
    if (iVar3 < 0) {
      frame_.sStack_a = -frame_.sStack_a;
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0018);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0019);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    }
    else {
      frame_.sStack_a = 0;
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0019);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0018);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    }
  }
  else {
    iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0019);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0018);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  }
  gui_numeric_set_format((GuiNumeric *)(uVar4),(uint16_t *)(&frame_.sStack_a),(uint8_t)(3),(uint8_t)(0));
  *(uint32_t *)&param_1->field_0x24 = 0;
  frame_.sStack_a = 0;
  iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0017);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0016);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  frame_.sStack_a = (short)*(uint32_t *)&param_1->field_0x24;
  uVar4 = menu_item_register((int)param_1->field_0x0,0x1bf000e);
  gui_numeric_set_format((GuiNumeric *)(uVar4),(uint16_t *)(&frame_.sStack_a),(uint8_t)(3),(uint8_t)(1));
  iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0011);
  pcVar2 = *(vfn_menu_rect_t *)(*(int *)(iVar3 + 0xc) + 0xf4);
  sVar1 = *(short *)(*(int *)(iVar3 + 0xc) + 0xf0);
  pcVar2(sVar1 + iVar3,2,0x14c,0x120,(uint16_t)(0x18),(uint16_t)(0x30));
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
  *(uint8_t *)&param_1->field_0x2a = 0;
  return 0x1bf0007;
}
