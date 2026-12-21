/* @k10d dispatch_mode_event @ 0x103ff7ee
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 090_sr_fl_menu (unit names are model-proposed)
 * purpose:
 *   Handles two event codes by updating a state byte and invoking virtual methods on an
 *   object retrieved via menu_item_register.
 * summary:
 *   Branches on param_2. For 0x184002e, reads setting 0xa9 and calls virtual slots on an
 *   object from menu_item_register, passing results from alloc_two_word_pair_1045bc2e. For
 *   0x1840015, updates a state byte at offset 0x21 based on RAM values and calls
 *   register_and_configure_menu_item_103ffe78. Returns a status code or 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "camera_settings_store.h"
#include "ui_screen_base.h"

/* WARNING: Instruction at (ram,0x103ff808) overlaps instruction at (ram,0x103ff806)
    */

uint32_t dispatch_mode_event(cls_105983cc *param_1,int param_2)

{
  short sVar1;
  char cVar2;
  int iVar3;
  uint32_t *puVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  int iVar7;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_24[5];
    uint32_t auStack_10[2];
  } frame_;
  if (param_2 == 0x184002e) {
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa9);
    if (iVar3 < 10) {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x184000b);
      iVar7 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar7 + 0x10);
      puVar4 = frame_.auStack_24 + 3;
      uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)puVar4, 0x1e8, 0x198));
      (((vtbl_entry*)(iVar7))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)puVar4, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x184000c);
      iVar7 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar7 + 0x10);
      uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)puVar4, 0x230, 0x198));
      (((vtbl_entry*)(iVar7))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)puVar4, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    }
    else {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x184000b);
      iVar7 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar7 + 0x10);
      uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, 0x1b8, 0x198));
      (((vtbl_entry*)(iVar7))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x184000c);
      iVar7 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar7 + 0x10);
      uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, 0x200, 0x198));
      (((vtbl_entry*)(iVar7))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    }
    uVar5 = get_setting_by_index((int)param_1,0x13);
    uVar6 = 0x184000e;
    param_1->field_0x20 = (char)uVar5;
  }
  else {
    uVar6 = 0;
    if (param_2 == 0x1840015) {
      if (param_1->field_0x21 == 0xff) {
        uVar5 = get_setting_by_index((int)param_1,0x12);
        param_1->field_0x21 = (char)uVar5;
      }
      frame_.auStack_24[0] = 0x1840018;
      frame_.auStack_24[1] = 0x184001b;
      frame_.auStack_24[2] = 0x184001e;
      cVar2 = param_1->field_0x21;
      iVar3 = 0xff;
      if (cRam10598384 == cVar2) {
        iVar3 = 0;
      }
      if (cRam10598385 == cVar2) {
        iVar3 = 1;
      }
      if (cRam10598386 == cVar2) {
        iVar3 = 2;
      }
      if (iVar3 != 0xff) { uVar6 = frame_.auStack_24[iVar3]; }
      param_1->field_0x21 = cVar2;
      register_and_configure_menu_item_103ffe78(param_1,iVar3);
    }
  }
  return uVar6;
}
