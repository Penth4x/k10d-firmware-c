/* @k10d dispatch_mode_transition_event_103f502c @ 0x103f502c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 088_capture_settings_menu (unit names are model-proposed)
 * purpose:
 *   Handles state machine transitions for a UI object by dispatching virtual calls based on
 *   event ID and settings.
 * summary:
 *   The function acts as a virtual method (slot 8) that processes specific event IDs
 *   (0x18d00af, 0x18d000b). It lazily initializes cached settings (0xa5, 0xa6) from the
 *   settings manager. Depending on the event and setting values (0xa7, 0xa8, 0x96), it
 *   triggers a sequence of virtual calls on an object obtained via menu_item_register,
 *   passing computed values derived from cached bytes and a lookup table at 0x10597e7c. It
 *   returns a new event ID to continue the state machine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "camera_settings_store.h"
#include "ui_screen_base.h"

/* WARNING: Instruction at (ram,0x103f53de) overlaps instruction at (ram,0x103f53dc)
    */

uint32_t dispatch_mode_transition_event_103f502c(cls_10597c80 *param_1,int param_2)

{
  short sVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  /* stock frame offsets 0x20..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_20[2];
    uint32_t auStack_18[2];
    uint32_t auStack_10[2];
  } frame_;
  uVar5 = 0;
  if (param_1->field_0x23 == 0xff) {
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa6);
    param_1->field_0x23 = (char)uVar2;
  }
  if (param_1->field_0x22 == 0xff) {
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa5);
    param_1->field_0x22 = (char)uVar2;
  }
  if (param_2 == 0x18d00af) {
    iVar3 = menu_item_register((int)param_1->field_0x0,(byte)param_1->field_0x23 + 0x18d0012);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa8);
    param_1->field_0x24 = (char)iVar3;
    if (iVar3 == 1) {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d005a);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    }
    else {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d005a);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    }
    iVar3 = menu_item_register((int)param_1->field_0x0,(byte)param_1->field_0x22 + 0x18d005d);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa7);
    param_1->field_0x24 = (char)iVar3;
    if (iVar3 == 1) {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a5);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    }
    else {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a5);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    }
    if (param_1->field_0x21 == '8') {
      uVar5 = 0x18d0010;
    }
    else if (param_1->field_0x21 == '7') {
      uVar5 = 0x18d005b;
    }
    else {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a6);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_20, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a7);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_20, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a8);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_20, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a9);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_20, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      uVar5 = 0x18d000b;
    }
  }
  else if (param_2 == 0x18d000b) {
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x96);
    if (iVar3 == 1) {
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa8);
      param_1->field_0x24 = (char)uVar5;
      update_object_fields_and_dispatch(param_1,param_1->field_0x23);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a8);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a7);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a6);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
      iVar4 = menu_item_register((int)param_1->field_0x0,0x18d00a9);
      iVar3 = *(int *)(iVar4 + 0xc);
      sVar1 = *(short *)(iVar3 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar4,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
      uVar5 = 0x18d000d;
    }
    else {
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa7);
      param_1->field_0x24 = (char)uVar5;
      update_object_fields_and_dispatch(param_1,param_1->field_0x22);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a6);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a7);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a8);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a9);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a7);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, *(ushort *)((uint)(byte)param_1->field_0x22 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x22 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x18d00a8);
      iVar4 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar2 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, *(ushort *)((uint)(byte)param_1->field_0x23 * 4 + 0x10597e7c/*ROM*/) - 0x18, *(ushort *)(((uint)(byte)param_1->field_0x23 * 2 + 1) * 2 + 0x10597e7c/*ROM*/) - 0x18));
      uVar5 = 0x18d000c;
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar3,uVar2);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    }
  }
  return uVar5;
}
