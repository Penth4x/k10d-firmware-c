/* @k10d build_menu_items_for_mode_103f58f2 @ 0x103f58f2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 088_capture_settings_menu (unit names are model-proposed)
 * purpose:
 *   Updates object state and executes a sequence of virtual calls based on the mode ID in
 *   param_2.
 * summary:
 *   The function branches on param_2 (0x18d000c, 0x18d000d, 0x18d0010, 0x18d005b) to update
 *   param_1[6] and specific settings (0x96, 0xa7, 0xa8). It then performs a series of
 *   virtual method calls (slots 2 and 1) on an object retrieved via menu_item_register,
 *   passing arguments derived from a lookup table at 0x10597e7c and object fields at
 *   offsets 0x22/0x23. The specific sequence of calls and arguments varies per mode ID.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "camera_settings_store.h"
#include "ui_screen_base.h"

/* WARNING: Instruction at (ram,0x103f5910) overlaps instruction at (ram,0x103f590e)
    */

void build_menu_items_for_mode_103f58f2(cls_10597c80 *param_1,int param_2)

{
  short sVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_28[2];
    uint32_t auStack_20[2];
    uint32_t auStack_18[2];
    uint32_t auStack_10[2];
  } frame_;
  if (param_2 == 0x18d000c) {
    param_1->field_0x18 = 0x18d000c;
    setting_set((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x96,0);
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa7);
    param_1->field_0x24 = (char)uVar2;
    update_object_fields_and_dispatch(param_1,param_1->field_0x22);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a6);
    iVar4 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar4 + 0x10);
    uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_28, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
    (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar2);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a7);
    iVar4 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar4 + 0x10);
    uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_28, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
    (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar2);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a8);
    iVar4 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar4 + 0x10);
    uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_28, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
    (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar2);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a9);
    iVar4 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar4 + 0x10);
    uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_28, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
    (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar2);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a7);
    iVar4 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar4 + 0x10);
    uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_28, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
    (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar2);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a8);
    iVar4 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar4 + 0x10);
    uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_28, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
    (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar2);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
  }
  else {
    param_1->field_0x18 = param_2;
    if (param_2 == 0x18d000d) {
      setting_set((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x96,1);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa8);
      param_1->field_0x24 = (char)uVar2;
      update_object_fields_and_dispatch(param_1,param_1->field_0x23);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a8);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_20, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a7);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_20, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a6);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_20, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a9);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_20, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    }
    else if (param_2 == 0x18d0010) {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a8);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a7);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a6);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a9);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa8);
      param_1->field_0x24 = (char)uVar2;
      update_object_fields_and_dispatch(param_1,param_1->field_0x23);
    }
    else if (param_2 == 0x18d005b) {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a9);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a6);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a7);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a8);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa7);
      param_1->field_0x24 = (char)uVar2;
      update_object_fields_and_dispatch(param_1,param_1->field_0x22);
    }
  }
  return;
}
