/* @k10d dispatch_state_based_on_setting @ 0x103fd1d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 089_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Reads a setting flag and dispatches a series of virtual calls with computed arguments
 *   based on the flag value.
 * summary:
 *   The function reads a byte at offset 9 of param_1 and a setting (0xa4) to determine the
 *   execution path. It calls read_byte_at_offset_5 and read_byte_at_offset_six to compute
 *   values stored at offsets 0x26 and 0x2a. Depending on the setting value (0 or 1), it
 *   performs multiple virtual calls (slots 2 and 3) on objects retrieved via
 *   menu_item_register, passing arguments prepared by alloc_two_word_pair_1045bc2e and
 *   gui_numeric_set_format. The logic branches on the setting value and a computed ushort value to
 *   execute different sequences of virtual method invocations.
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

void dispatch_state_based_on_setting(cls_10597dcc *_self_p1)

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

  rtc_clock_get_home_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar4 + 4)), (uint16_t *)((int)param_1 + 0x2a), (uint)*(byte *)((int)param_1 + 0x22), cVar3 != '\0');
  bVar6 = read_byte_at_offset_5((char *)((int)param_1 + 0x2a));
  *(ushort *)((int)param_1 + 0x26) = (ushort)bVar6;
  bVar6 = read_byte_at_offset_six((char *)((int)param_1 + 0x2a));
  *(ushort *)(param_1 + 10) = (ushort)bVar6;
  iVar4 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1[2]),0xa4);
  *(char *)((int)param_1 + 0x25) = (char)iVar4;
  if (iVar4 == 0) {
    iVar4 = menu_item_register(*param_1,0x18e006a);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x1e8, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18e006b);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x230, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18e006c);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x218, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18e006d);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x260, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18e006e);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x260, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    uVar5 = menu_item_register(*param_1,0x18e006a);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)((int)param_1 + 0x26),(uint8_t)(2),(uint8_t)(0));
    uVar5 = menu_item_register(*param_1,0x18e006b);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(param_1 + 10),(uint8_t)(2),(uint8_t)(0));
    iVar4 = menu_item_register(*param_1,0x18e006a);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    iVar4 = menu_item_register(*param_1,0x18e006c);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    iVar4 = menu_item_register(*param_1,0x18e006b);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    iVar4 = menu_item_register(*param_1,0x18e006d);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
    iVar4 = menu_item_register(*param_1,0x18e006e);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
  }
  else if (iVar4 == 1) {
    iVar4 = menu_item_register(*param_1,0x18e006a);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x1b8, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18e006b);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x200, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18e006c);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x1e8, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18e006d);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x230, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar4 = menu_item_register(*param_1,0x18e006e);
    iVar7 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar5 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x230, 0x198));
    (((vtbl_entry*)(iVar7))[2].fn)(iVar4 + sVar1,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    uVar2 = *(ushort *)((int)param_1 + 0x26);
    if (uVar2 == 0) {
      frame_.sStack_a = 0xc;
      uVar5 = menu_item_register(*param_1,0x18e006a);
      gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&frame_.sStack_a),(uint8_t)(2),(uint8_t)(0));
      iVar4 = menu_item_register(*param_1,0x18e006e);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register(*param_1,0x18e006d);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    }
    else if (uVar2 < 0xc) {
      uVar5 = menu_item_register(*param_1,0x18e006a);
      gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)((int)param_1 + 0x26),(uint8_t)(2),(uint8_t)(0));
      iVar4 = menu_item_register(*param_1,0x18e006e);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register(*param_1,0x18e006d);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    }
    else if (uVar2 == 0xc) {
      uVar5 = menu_item_register(*param_1,0x18e006a);
      gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)((int)param_1 + 0x26),(uint8_t)(2),(uint8_t)(0));
      iVar4 = menu_item_register(*param_1,0x18e006d);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register(*param_1,0x18e006e);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    }
    else {
      frame_.sStack_a = uVar2 - 0xc;
      uVar5 = menu_item_register(*param_1,0x18e006a);
      gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&frame_.sStack_a),(uint8_t)(2),(uint8_t)(0));
      iVar4 = menu_item_register(*param_1,0x18e006d);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
      iVar4 = menu_item_register(*param_1,0x18e006e);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    }
    iVar4 = menu_item_register(*param_1,0x18e006a);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    iVar4 = menu_item_register(*param_1,0x18e006c);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
    uVar5 = menu_item_register(*param_1,0x18e006b);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(param_1 + 10),(uint8_t)(2),(uint8_t)(0));
    iVar4 = menu_item_register(*param_1,0x18e006b);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
  }
  return;
}
