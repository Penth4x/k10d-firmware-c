/* @k10d compute_ev_offset_and_dispatch @ 0x103f9a02
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 089_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Calculates an exposure value offset from settings and dispatches UI update events.
 * summary:
 *   The function reads settings 0xa4, 0xa5, and 0xa7 to determine an exposure offset. It
 *   performs arithmetic on values from a table at 0x10597f98, dividing by 0x3c (60) to
 *   derive a short offset and a remainder. It then dispatches multiple virtual calls and
 *   event messages (via menu_item_register and gui_numeric_set_format) to update the interface,
 *   likely reflecting the calculated EV shift.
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
#include "gui_glyph_text.h"

void compute_ev_offset_and_dispatch(cls_10597d1c *_self_p1)

{
  int *param_1 = (int *)(void *)_self_p1;
  short sVar1;
  ushort uVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  byte bVar10;
  uint32_t uVar7;
  uint uVar8;
  void *pvVar9;
  char *pcVar11;
  void *pvVar12;
  int iVar13;
  bool bVar14;
  /* stock frame offsets 0x19..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[3];
    byte abStack_19[5];
    uint32_t auStack_14[2];
    uint8_t pad_1_[2];
    short sStack_a;
  } frame_;
  frame_.sStack_a = 0;
  bVar14 = *(char *)(param_1 + 9) != '\0';
  iVar6 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();

  pvVar12 = (void *)(uint)bVar14;
  rtc_clock_get_home_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar6 + 4)), (uint16_t *)((int)param_1 + 0x2e), (uint)*(byte *)((int)param_1 + 0x22), bVar14);
  bVar10 = read_byte_at_offset_5((char *)((int)param_1 + 0x2e));
  *(ushort *)((int)param_1 + 0x26) = (ushort)bVar10;
  bVar10 = read_byte_at_offset_six((char *)((int)param_1 + 0x2e));
  *(ushort *)(param_1 + 10) = (ushort)bVar10;
  iVar6 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1[2]),0xa4);
  *(char *)((int)param_1 + 0x25) = (char)iVar6;
  if (iVar6 == 0) {
    iVar6 = menu_item_register(*param_1,0x18f006a);
    iVar13 = *(int *)(iVar6 + 0xc);
    sVar1 = *(short *)(iVar13 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x1e8, 0x198));
    (((vtbl_entry*)(iVar13))[2].fn)(iVar6 + sVar1,uVar7);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar6 = menu_item_register(*param_1,0x18f006b);
    iVar13 = *(int *)(iVar6 + 0xc);
    sVar1 = *(short *)(iVar13 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x230, 0x198));
    (((vtbl_entry*)(iVar13))[2].fn)(iVar6 + sVar1,uVar7);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar6 = menu_item_register(*param_1,0x18f006c);
    iVar13 = *(int *)(iVar6 + 0xc);
    sVar1 = *(short *)(iVar13 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x218, 0x198));
    (((vtbl_entry*)(iVar13))[2].fn)(iVar6 + sVar1,uVar7);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar6 = menu_item_register(*param_1,0x18f006d);
    iVar13 = *(int *)(iVar6 + 0xc);
    sVar1 = *(short *)(iVar13 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x260, 0x198));
    (((vtbl_entry*)(iVar13))[2].fn)(iVar6 + sVar1,uVar7);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar6 = menu_item_register(*param_1,0x18f006e);
    iVar13 = *(int *)(iVar6 + 0xc);
    sVar1 = *(short *)(iVar13 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x260, 0x198));
    (((vtbl_entry*)(iVar13))[2].fn)(iVar6 + sVar1,uVar7);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    uVar7 = menu_item_register(*param_1,0x18f006a);
    gui_numeric_set_format((GuiNumeric *)(uVar7),(uint16_t *)((int)param_1 + 0x26),(uint8_t)(2),(uint8_t)(0));
    uVar7 = menu_item_register(*param_1,0x18f006b);
    pvVar12 = (void *)0x0;
    gui_numeric_set_format((GuiNumeric *)(uVar7),(uint16_t *)(param_1 + 10),(uint8_t)(2),(uint8_t)(0));
    iVar6 = menu_item_register(*param_1,0x18f006a);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    iVar6 = menu_item_register(*param_1,0x18f006c);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    iVar6 = menu_item_register(*param_1,0x18f006b);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    iVar6 = menu_item_register(*param_1,0x18f006d);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
    iVar6 = menu_item_register(*param_1,0x18f006e);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
  }
  else if (iVar6 == 1) {
    iVar6 = menu_item_register(*param_1,0x18f006a);
    iVar13 = *(int *)(iVar6 + 0xc);
    sVar1 = *(short *)(iVar13 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x1b8, 0x198));
    (((vtbl_entry*)(iVar13))[2].fn)(iVar6 + sVar1,uVar7);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar6 = menu_item_register(*param_1,0x18f006b);
    iVar13 = *(int *)(iVar6 + 0xc);
    sVar1 = *(short *)(iVar13 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x200, 0x198));
    (((vtbl_entry*)(iVar13))[2].fn)(iVar6 + sVar1,uVar7);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar6 = menu_item_register(*param_1,0x18f006c);
    iVar13 = *(int *)(iVar6 + 0xc);
    sVar1 = *(short *)(iVar13 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x1e8, 0x198));
    (((vtbl_entry*)(iVar13))[2].fn)(iVar6 + sVar1,uVar7);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar6 = menu_item_register(*param_1,0x18f006d);
    iVar13 = *(int *)(iVar6 + 0xc);
    sVar1 = *(short *)(iVar13 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x230, 0x198));
    (((vtbl_entry*)(iVar13))[2].fn)(iVar6 + sVar1,uVar7);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    iVar6 = menu_item_register(*param_1,0x18f006e);
    iVar13 = *(int *)(iVar6 + 0xc);
    sVar1 = *(short *)(iVar13 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x230, 0x198));
    (((vtbl_entry*)(iVar13))[2].fn)(iVar6 + sVar1,uVar7);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
    uVar2 = *(ushort *)((int)param_1 + 0x26);
    if (uVar2 == 0) {
      frame_.sStack_a = 0xc;
      uVar7 = menu_item_register(*param_1,0x18f006a);
      gui_numeric_set_format((GuiNumeric *)(uVar7),(uint16_t *)(&frame_.sStack_a),(uint8_t)(2),(uint8_t)(0));
      iVar6 = menu_item_register(*param_1,0x18f006e);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
      iVar6 = menu_item_register(*param_1,0x18f006d);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    }
    else if (uVar2 < 0xc) {
      uVar7 = menu_item_register(*param_1,0x18f006a);
      gui_numeric_set_format((GuiNumeric *)(uVar7),(uint16_t *)((int)param_1 + 0x26),(uint8_t)(2),(uint8_t)(0));
      iVar6 = menu_item_register(*param_1,0x18f006e);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
      iVar6 = menu_item_register(*param_1,0x18f006d);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    }
    else if (uVar2 == 0xc) {
      uVar7 = menu_item_register(*param_1,0x18f006a);
      gui_numeric_set_format((GuiNumeric *)(uVar7),(uint16_t *)((int)param_1 + 0x26),(uint8_t)(2),(uint8_t)(0));
      iVar6 = menu_item_register(*param_1,0x18f006d);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
      iVar6 = menu_item_register(*param_1,0x18f006e);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    }
    else {
      frame_.sStack_a = uVar2 - 0xc;
      uVar7 = menu_item_register(*param_1,0x18f006a);
      gui_numeric_set_format((GuiNumeric *)(uVar7),(uint16_t *)(&frame_.sStack_a),(uint8_t)(2),(uint8_t)(0));
      iVar6 = menu_item_register(*param_1,0x18f006d);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
      iVar6 = menu_item_register(*param_1,0x18f006e);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    }
    iVar6 = menu_item_register(*param_1,0x18f006a);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    iVar6 = menu_item_register(*param_1,0x18f006c);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    uVar7 = menu_item_register(*param_1,0x18f006b);
    pvVar12 = (void *)0x0;
    gui_numeric_set_format((GuiNumeric *)(uVar7),(uint16_t *)(param_1 + 10),(uint8_t)(2),(uint8_t)(0));
    iVar6 = menu_item_register(*param_1,0x18f006b);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
  }
  cVar3 = *(char *)(param_1 + 9);
  iVar6 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1[2]),0xa7);
  iVar13 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1[2]),0xa5);
  uVar5 = *(uint *)(iVar13 * 4 + 0x10597f98/*ROM*/);
  if (iVar6 == 1) {
    uVar5 = uVar5 + 0xe10;
  }
  uVar5 = uVar5 / 0x3c;
  uVar4 = *(uint *)((uint)*(byte *)((int)param_1 + 0x22) * 4 + 0x10597f98/*ROM*/);
  if (cVar3 == '\x01') {
    uVar4 = uVar4 + 0xe10;
  }
  uVar4 = uVar4 / 0x3c;
  if (uVar4 < uVar5) {
    uVar8 = uVar5 - uVar4;
  }
  else {
    uVar8 = uVar4 - uVar5;
  }
  sVar1 = (short)(uVar8 / 0x3c);
  *(short *)((int)param_1 + 0x2a) = sVar1;
  *(short *)(param_1 + 0xb) = (short)uVar8 + sVar1 * -0x3c;
  pvVar9 = (void *)menu_item_register(*param_1,0x18f006f);
  frame_.abStack_19[0] = 0;
  frame_.abStack_19[1] = 0;
  frame_.abStack_19[2] = 0;
  frame_.abStack_19[3] = 0;
  frame_.abStack_19[4] = 0;
  if (uVar4 < uVar5) {
    pcVar11 = (char *)0x10597dac/*ROM*/;
  }
  else if ((void *)(uint)*(ushort *)((int)param_1 + 0x2a) == 0) {
    pcVar11 = (char *)0x10597db4/*ROM*/;
  }
  else {
    pcVar11 = (char *)0x10597db0/*ROM*/;
  }
  format_string_to_buffer_10545140(frame_.abStack_19,pcVar11,(char *)(uint)*(ushort *)((int)param_1 + 0x2a),pvVar12);
  gui_glyph_text_draw(pvVar9,frame_.abStack_19);
  uVar7 = menu_item_register(*param_1,0x18f0070);
  gui_numeric_set_format((GuiNumeric *)(uVar7),(uint16_t *)(param_1 + 0xb),(uint8_t)(2),(uint8_t)(0));
  menu_item_register(*param_1,0x18f006a);
  iVar6 = menu_item_register(*param_1,0x18f006f);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
  iVar6 = menu_item_register(*param_1,0x18f0071);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
  iVar6 = menu_item_register(*param_1,0x18f0070);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);

  return;
}
