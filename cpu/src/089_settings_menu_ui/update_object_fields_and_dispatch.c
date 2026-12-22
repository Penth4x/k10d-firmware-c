/* @k10d update_object_fields_and_dispatch @ 0x103f6388
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 089_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Updates fields in a struct based on a setting flag and dispatches virtual calls with
 *   computed parameters.
 * summary:
 *   The function reads a flag from param_1 and calls rtc_clock_get_home_time. It then
 *   reads two values via read_byte_at_offset_5/fc and stores them in param_1. Based on
 *   setting_get(param_1[2], 0xa4), it branches to send a series of virtual calls with
 *   different parameters (0x1e8, 0x230, etc.) and updates specific fields in param_1 (0x26,
 *   0x2a).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_pair_mgr.h"
#include "gui_point.h"
#include "camera_settings_store.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"

void update_object_fields_and_dispatch(cls_10597c80 *_self_p1,uint32_t param_2)

{
  int *param_1 = (int *)(void *)_self_p1;
  short sVar1;
  ushort uVar2;
  char cVar3;
  int iVar4;
  byte bVar6;
  uint32_t uVar5;
  int iVar7;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_14[2];
    uint8_t pad_0_[2];
    short sStack_a;
  } frame_;
  frame_.sStack_a = 0;
  cVar3 = *(char *)(param_1 + 9);
  iVar4 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();

  rtc_clock_get_home_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar4 + 4)), (uint16_t *)((int)param_1 + 0x2a), param_2, cVar3 != '\0')
  ;
  bVar6 = read_byte_at_offset_5((char *)((int)param_1 + 0x2a));
  *(ushort *)((int)param_1 + 0x26) = (ushort)bVar6;
  bVar6 = read_byte_at_offset_six((char *)((int)param_1 + 0x2a));
  *(ushort *)(param_1 + 10) = (ushort)bVar6;
  iVar4 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1[2]),0xa4);
  *(char *)((int)param_1 + 0x25) = (char)iVar4;
  if (iVar4 == 0) {
    iVar4 = menu_item_register(*param_1,0x18d00aa);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x1e8, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18d00ab);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x230, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18d00ac);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x218, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18d00ad);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x260, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18d00ae);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x260, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    uVar5 = menu_item_register(*param_1,0x18d00aa);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)((int)param_1 + 0x26),(uint8_t)(2),(uint8_t)(0));
    uVar5 = menu_item_register(*param_1,0x18d00ab);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(param_1 + 10),(uint8_t)(2),(uint8_t)(0));
    iVar4 = menu_item_register(*param_1,0x18d00aa);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    iVar4 = menu_item_register(*param_1,0x18d00ac);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    iVar4 = menu_item_register(*param_1,0x18d00ab);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    iVar4 = menu_item_register(*param_1,0x18d00ad);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
    iVar4 = menu_item_register(*param_1,0x18d00ae);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
  }
  else if (iVar4 == 1) {
    iVar4 = menu_item_register(*param_1,0x18d00aa);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x1b8, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18d00ab);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x200, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18d00ac);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x1e8, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18d00ad);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x230, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18d00ae);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x230, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    uVar2 = *(ushort *)((int)param_1 + 0x26);
    if (uVar2 == 0) {
      frame_.sStack_a = 0xc;
      uVar5 = menu_item_register(*param_1,0x18d00aa);
      gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&frame_.sStack_a),(uint8_t)(2),(uint8_t)(0));
      iVar4 = menu_item_register(*param_1,0x18d00ae);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register(*param_1,0x18d00ad);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    }
    else if (uVar2 < 0xc) {
      uVar5 = menu_item_register(*param_1,0x18d00aa);
      gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)((int)param_1 + 0x26),(uint8_t)(2),(uint8_t)(0));
      iVar4 = menu_item_register(*param_1,0x18d00ae);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register(*param_1,0x18d00ad);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    }
    else if (uVar2 == 0xc) {
      uVar5 = menu_item_register(*param_1,0x18d00aa);
      gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)((int)param_1 + 0x26),(uint8_t)(2),(uint8_t)(0));
      iVar4 = menu_item_register(*param_1,0x18d00ad);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register(*param_1,0x18d00ae);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    }
    else {
      frame_.sStack_a = uVar2 - 0xc;
      uVar5 = menu_item_register(*param_1,0x18d00aa);
      gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&frame_.sStack_a),(uint8_t)(2),(uint8_t)(0));
      iVar4 = menu_item_register(*param_1,0x18d00ad);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register(*param_1,0x18d00ae);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    }
    iVar4 = menu_item_register(*param_1,0x18d00aa);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    iVar4 = menu_item_register(*param_1,0x18d00ac);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    uVar5 = menu_item_register(*param_1,0x18d00ab);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(param_1 + 10),(uint8_t)(2),(uint8_t)(0));
    iVar4 = menu_item_register(*param_1,0x18d00ab);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
  }
  return;
}
