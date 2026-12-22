/* @k10d build_mode_specific_menu @ 0x103ee8da
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 085_sr_settings_menu (unit names are model-proposed)
 * purpose:
 *   Dispatches on a mode ID to read settings and update multiple object fields via virtual
 *   calls and helper functions.
 * summary:
 *   The function checks if param_2 equals 0x19100a9. If so, it reads settings 0xa9 and
 *   0xb2, retrieves values via get_setting_by_index, and updates a series of fields
 *   (indices 5-10, 0x14-0x17, 0x47-0x50) using gui_numeric_set_format and virtual method calls. It
 *   splits some values into tens and units digits and calls several helper functions
 *   (register_menu_items_with_settings, build_menu_items_for_mode_103efe12,
 *   build_menu_with_setting_items, lookup_byte_in_table_and_call,
 *   map_byte_to_index_and_call_103f1a02, map_byte_to_index_and_call_103f1a54).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "settings_pair_mgr.h"
#include "gui_point.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "cpucom_cam_ctrl.h"
#include "camera_settings_store.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"
#include "ev_display_mapping.h"

/* WARNING: Instruction at (ram,0x103ee91e) overlaps instruction at (ram,0x103ee91c)
    */

uint32_t build_mode_specific_menu(cls_10597b5c *param_1,int param_2)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint32_t uVar9;
  uint uVar10;
  ushort uVar11;
  uint *puVar12;
  int iVar13;
  /* stock frame offsets 0xfc..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_fc;
    uint8_t pad_0_[4];
    int iStack_f4;
    uint8_t pad_1_[16];
    uint auStack_e0[51];
    uint32_t auStack_14[2];
    ushort auStack_c[2];
  } frame_;
  iVar3 = cpucom_cam_ctrl_mgr_instance();
  cpucom_cam_ctrl_write_exposure_settings((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(iVar3 + 4)),param_1->field_0x8);
  uVar4 = get_or_init_heap_block();
  frame_.auStack_c[0] = 0;
  if (param_2 == 0x19100a9) {
    frame_.auStack_c[1] = 0;
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa9);
    if (iVar3 < 10) {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1910006);
      iVar13 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar13 + 0x10);
      puVar12 = frame_.auStack_e0 + 0x31;
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)puVar12, 0x1e8, 0x198));
      (((vtbl_entry*)(iVar13))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)puVar12, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1910007);
      iVar13 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar13 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)puVar12, 0x230, 0x198));
      (((vtbl_entry*)(iVar13))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)puVar12, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    }
    else {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1910006);
      iVar13 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar13 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x1b8, 0x198));
      (((vtbl_entry*)(iVar13))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1910007);
      iVar13 = *(int *)(iVar3 + 0xc);
      sVar1 = *(short *)(iVar13 + 0x10);
      uVar5 = (uint32_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_14, 0x200, 0x198));
      (((vtbl_entry*)(iVar13))[2].fn)(sVar1 + iVar3,uVar5);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_14, 2);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    }
    frame_.auStack_e0[0] = 0x1910009;
    frame_.auStack_e0[1] = 0x191000a;
    frame_.auStack_e0[2] = 0x191000b;
    frame_.auStack_e0[3] = 0x191000c;
    frame_.auStack_e0[4] = 0x191000d;
    frame_.auStack_e0[5] = 0x191000e;
    frame_.auStack_e0[6] = 0x191000f;
    frame_.auStack_e0[7] = 0x1910010;
    frame_.auStack_e0[8] = 0x1910011;
    iVar13 = 2;
    iVar3 = 0;
    do {
      iVar6 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar3));
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
      iVar6 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar3 + 4));
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
      iVar6 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar3 + 8));
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
      iVar13 = iVar13 + -1;
      iVar3 = iVar3 + 0xc;
    } while (-1 < iVar13);
    uVar5 = get_setting_by_index((int)param_1,0x48);
    uVar7 = map_mode_index_to_code_1045b524(uVar4,uVar5);
    uVar10 = 0xff;
    uVar8 = 0;
    iVar3 = 2;
    do {
      if (*(byte *)(uVar8 + 0x105979fc/*ROM*/) == uVar7) {
        uVar10 = uVar8 & 0xff;
      }
      if (*(byte *)(uVar8 + 0x105979fd/*ROM*/) == uVar7) {
        uVar10 = uVar8 + 1 & 0xff;
      }
      if (*(byte *)(uVar8 + 0x105979fe/*ROM*/) == uVar7) {
        uVar10 = uVar8 + 2 & 0xff;
      }
      iVar3 = iVar3 + -1;
      uVar8 = uVar8 + 3;
    } while (-1 < iVar3);
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[uVar10]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xb2);
    uVar9 = get_setting_by_index((int)param_1,0x4c);
    iVar3 = lookup_two_byte_table_entry_1045a89c(uVar4,uVar5,uVar9);
    if (iVar3 < 0) {
      iVar13 = menu_item_register((int)param_1->field_0x0,0x1910017);
      (((vtbl_entry*)(*(int *)(iVar13 + 0xc)))[1].fn)(iVar13 + *(short *)(*(int *)(iVar13 + 0xc) + 8),1)
      ;
      iVar13 = menu_item_register((int)param_1->field_0x0,0x1910016);
      (((vtbl_entry*)(*(int *)(iVar13 + 0xc)))[1].fn)(iVar13 + *(short *)(*(int *)(iVar13 + 0xc) + 8),0)
      ;
      frame_.auStack_c[0] = -(ushort)iVar3;
    }
    else if (iVar3 < 1) {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1910017);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1910016);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    }
    else {
      iVar13 = menu_item_register((int)param_1->field_0x0,0x1910016);
      (((vtbl_entry*)(*(int *)(iVar13 + 0xc)))[1].fn)(iVar13 + *(short *)(*(int *)(iVar13 + 0xc) + 8),1)
      ;
      iVar13 = menu_item_register((int)param_1->field_0x0,0x1910017);
      (((vtbl_entry*)(*(int *)(iVar13 + 0xc)))[1].fn)(iVar13 + *(short *)(*(int *)(iVar13 + 0xc) + 8),0)
      ;
      frame_.auStack_c[0] = (ushort)iVar3;
    }
    frame_.auStack_c[1] = frame_.auStack_c[0] / 10;
    uVar5 = menu_item_register((int)param_1->field_0x0,0x1910013);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&frame_.auStack_c[1]),(uint8_t)(1),(uint8_t)(1));
    iVar3 = menu_item_register((int)param_1->field_0x0,0x1910013);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    frame_.auStack_c[1] = frame_.auStack_c[0] % 10;
    uVar5 = menu_item_register((int)param_1->field_0x0,0x1910014);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&frame_.auStack_c[1]),(uint8_t)(1),(uint8_t)(1));
    iVar3 = menu_item_register((int)param_1->field_0x0,0x1910014);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    frame_.auStack_e0[9] = 0x1910018;
    frame_.auStack_e0[10] = 0x1910019;
    frame_.auStack_e0[0xb] = 0x191001a;
    frame_.auStack_e0[0xc] = 0x191001b;
    frame_.auStack_e0[0xd] = 0x191001c;
    frame_.auStack_e0[0xe] = 0x191001d;
    frame_.auStack_e0[0xf] = 0x191001e;
    frame_.auStack_e0[0x10] = 0x191001f;
    frame_.auStack_e0[0x11] = 0x1910020;
    frame_.iStack_f4 = 2;
    iVar3 = 0;
    do {
      iVar13 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar3 + 0x24))
      ;
      (((vtbl_entry*)(*(int *)(iVar13 + 0xc)))[1].fn)(iVar13 + *(short *)(*(int *)(iVar13 + 0xc) + 8),0)
      ;
      iVar13 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar3 + 0x28))
      ;
      (((vtbl_entry*)(*(int *)(iVar13 + 0xc)))[1].fn)(iVar13 + *(short *)(*(int *)(iVar13 + 0xc) + 8),0)
      ;
      iVar13 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar3 + 0x2c))
      ;
      (((vtbl_entry*)(*(int *)(iVar13 + 0xc)))[1].fn)(iVar13 + *(short *)(*(int *)(iVar13 + 0xc) + 8),0)
      ;
      iVar3 = iVar3 + 0xc;
      frame_.iStack_f4 = frame_.iStack_f4 + -1;
    } while (-1 < frame_.iStack_f4);
    uVar10 = get_setting_by_index((int)param_1,0x15);
    uVar8 = 0xff;
    uVar7 = 0;
    iVar3 = 2;
    do {
      if (*(byte *)(uVar7 + 0x10597a05/*ROM*/) == uVar10) {
        uVar8 = uVar7 & 0xff;
      }
      if (*(byte *)(uVar7 + 0x10597a06/*ROM*/) == uVar10) {
        uVar8 = uVar7 + 1 & 0xff;
      }
      if (*(byte *)(uVar7 + 0x10597a07/*ROM*/) == uVar10) {
        uVar8 = uVar7 + 2 & 0xff;
      }
      iVar3 = iVar3 + -1;
      uVar7 = uVar7 + 3;
    } while (-1 < iVar3);
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[uVar8 + 9]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    frame_.auStack_e0[0x12] = 0x1910021;
    frame_.auStack_e0[0x13] = 0x1910022;
    frame_.auStack_e0[0x14] = 0x1910023;
    frame_.auStack_e0[0x15] = 0x1910024;
    frame_.auStack_e0[0x16] = 0x1910025;
    frame_.auStack_e0[0x17] = 0x1910026;
    frame_.auStack_e0[0x18] = 0x1910027;
    iVar13 = 1;
    iVar3 = 0;
    do {
      iVar6 = iVar3;
      iVar3 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar6 + 0x48));
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar6 + 0x4c));
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar6 + 0x50));
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar13 = iVar13 + -1;
      iVar3 = iVar6 + 0xc;
    } while (-1 < iVar13);
    iVar3 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar6 + 0x54));
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    uVar8 = get_setting_by_index((int)param_1,0x14);
    uVar7 = 0xff;
    iVar3 = 1;
    uVar10 = 0;
    do {
      uVar2 = uVar10;
      if (*(byte *)(uVar2 + 0x10597a0e/*ROM*/) == uVar8) {
        uVar7 = uVar2 & 0xff;
      }
      if (*(byte *)(uVar2 + 0x10597a0f/*ROM*/) == uVar8) {
        uVar7 = uVar2 + 1 & 0xff;
      }
      if (*(byte *)(uVar2 + 0x10597a10/*ROM*/) == uVar8) {
        uVar7 = uVar2 + 2 & 0xff;
      }
      iVar3 = iVar3 + -1;
      uVar10 = uVar2 + 3;
    } while (-1 < iVar3);
    if (*(byte *)(uVar2 + 0x10597a11/*ROM*/) == uVar8) {
      uVar7 = uVar2 + 3 & 0xff;
    }
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[uVar7 + 0x12]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    register_menu_items_with_settings(param_1);
    frame_.auStack_e0[0x19] = 0x1910036;
    frame_.auStack_e0[0x1a] = 0x1910037;
    frame_.auStack_e0[0x1b] = 0x1910038;
    frame_.auStack_e0[0x1c] = 0x1910039;
    frame_.auStack_e0[0x1d] = 0x191003a;
    frame_.auStack_e0[0x1e] = 0x191003b;
    frame_.auStack_e0[0x1f] = 0x191003c;
    frame_.auStack_e0[0x20] = 0x191003d;
    frame_.auStack_e0[0x21] = 0x191003e;
    frame_.auStack_e0[0x22] = 0x191003f;
    frame_.auStack_e0[0x23] = 0x1910040;
    frame_.auStack_e0[0x24] = 0x1910041;
    frame_.auStack_e0[0x25] = 0x1910042;
    frame_.iStack_fc = 3;
    iVar3 = 0;
    do {
      iVar13 = iVar3;
      iVar3 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar13 + 100));
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar13 + 0x68))
      ;
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar13 + 0x6c))
      ;
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      frame_.iStack_fc = frame_.iStack_fc + -1;
      iVar3 = iVar13 + 0xc;
    } while (-1 < frame_.iStack_fc);
    iVar3 = menu_item_register((int)param_1->field_0x0,*(uint *)((int)frame_.auStack_e0 + iVar13 + 0x70));
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xb2);
    if (iVar3 == 0) {
      uVar8 = get_setting_by_index((int)param_1,0x16);
      iVar3 = 3;
      uVar10 = 0;
      do {
        uVar2 = uVar10;
        if (*(byte *)(uVar2 + 0x10597a15/*ROM*/) == uVar8) {
          uVar7 = uVar2 & 0xff;
        }
        if (*(byte *)(uVar2 + 0x10597a16/*ROM*/) == uVar8) {
          uVar7 = uVar2 + 1 & 0xff;
        }
        if (*(byte *)(uVar2 + 0x10597a17/*ROM*/) == uVar8) {
          uVar7 = uVar2 + 2 & 0xff;
        }
        iVar3 = iVar3 + -1;
        uVar10 = uVar2 + 3;
      } while (-1 < iVar3);
      if (*(byte *)(uVar2 + 0x10597a18/*ROM*/) == uVar8) {
        uVar7 = uVar2 + 3 & 0xff;
      }
      iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[uVar7 + 0x19]);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    }
    else if (iVar3 == 1) {
      uVar8 = get_setting_by_index((int)param_1,0x17);
      iVar3 = 3;
      uVar10 = 0;
      do {
        uVar2 = uVar10;
        if (*(byte *)(uVar2 + 0x10597a15/*ROM*/) == uVar8) {
          uVar7 = uVar2 & 0xff;
        }
        if (*(byte *)(uVar2 + 0x10597a16/*ROM*/) == uVar8) {
          uVar7 = uVar2 + 1 & 0xff;
        }
        if (*(byte *)(uVar2 + 0x10597a17/*ROM*/) == uVar8) {
          uVar7 = uVar2 + 2 & 0xff;
        }
        iVar3 = iVar3 + -1;
        uVar10 = uVar2 + 3;
      } while (-1 < iVar3);
      if (*(byte *)(uVar2 + 0x10597a18/*ROM*/) == uVar8) {
        uVar7 = uVar2 + 3 & 0xff;
      }
      iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[uVar7 + 0x19]);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    }
    uVar5 = get_setting_by_index((int)param_1,0x50);
    frame_.auStack_c[0] = (ushort)uVar5;
    uVar9 = menu_item_register((int)param_1->field_0x0,0x191004a);
    gui_numeric_set_format((GuiNumeric *)(uVar9),(uint16_t *)(&frame_.auStack_c[0]),(uint8_t)(1),(uint8_t)(1));
    iVar3 = menu_item_register((int)param_1->field_0x0,0x191004a);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xb2);
    if (iVar3 == 1) {
      uVar9 = get_setting_by_index((int)param_1,0x4f);
      uVar9 = ev_FUN_1045b18e((uint32_t)(uVar4), (uint32_t)(uVar9));
    }
    else {
      uVar9 = get_setting_by_index((int)param_1,0x4f);
      uVar9 = ev_FUN_1045b164((uint32_t)(uVar4), (uint32_t)(uVar9));
    }
    iVar3 = ev_map_index_to_offset_1045a954(uVar4,uVar5,uVar9);
    uVar11 = (ushort)(iVar3 / 10);
    frame_.auStack_c[0] = uVar11;
    uVar4 = menu_item_register((int)param_1->field_0x0,0x1910048);
    gui_numeric_set_format((GuiNumeric *)(uVar4),(uint16_t *)(&frame_.auStack_c[0]),(uint8_t)(1),(uint8_t)(1));
    iVar13 = menu_item_register((int)param_1->field_0x0,0x1910048);
    (((vtbl_entry*)(*(int *)(iVar13 + 0xc)))[1].fn)(iVar13 + *(short *)(*(int *)(iVar13 + 0xc) + 8),1);
    frame_.auStack_c[0] = (short)iVar3 + uVar11 * -10;
    uVar4 = menu_item_register((int)param_1->field_0x0,0x1910049);
    gui_numeric_set_format((GuiNumeric *)(uVar4),(uint16_t *)(&frame_.auStack_c[0]),(uint8_t)(1),(uint8_t)(1));
    iVar3 = menu_item_register((int)param_1->field_0x0,0x1910049);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    build_menu_items_for_mode_103efe12(param_1);
    iVar3 = get_setting_by_index((int)param_1,8);
    uVar10 = get_setting_by_index((int)param_1,(uint)(iVar3 != 0));
    lookup_byte_in_table_and_call(param_1,uVar10);
    build_menu_with_setting_items(param_1);
    iVar3 = get_setting_by_index((int)param_1,8);
    if (iVar3 == 0) {
      iVar3 = 3;
    }
    else {
      iVar3 = 4;
    }
    uVar10 = get_setting_by_index((int)param_1,iVar3);
    map_byte_to_index_and_call_103f1a02(param_1,uVar10);
    frame_.auStack_e0[0x26] = 0x191009a;
    iVar3 = get_setting_by_index((int)param_1,0x47);
    if (iVar3 == 0) {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x191009d);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x191009e);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      frame_.auStack_e0[0x27] = 0x191009b;
      frame_.auStack_e0[0x28] = 0x191009c;
    }
    else {
      iVar3 = menu_item_register((int)param_1->field_0x0,0x191009b);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x191009c);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      frame_.auStack_e0[0x27] = 0x191009d;
      frame_.auStack_e0[0x28] = 0x191009e;
    }
    iVar13 = 0xff;
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[0x26]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[0x27]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[0x28]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    uVar10 = get_setting_by_index((int)param_1,5);
    if ((*(uint8_t *)0x10597a7a/*ROM*/) == uVar10) {
      iVar13 = 0;
    }
    if ((*(uint8_t *)0x10597a7b/*ROM*/) == uVar10) {
      iVar13 = 1;
    }
    if ((*(uint8_t *)0x10597a7c/*ROM*/) == uVar10) {
      iVar13 = 2;
    }
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[iVar13 + 0x26]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    frame_.auStack_e0[0x29] = 0x191009f;
    frame_.auStack_e0[0x2a] = 0x19100a0;
    frame_.auStack_e0[0x2b] = 0x19100a1;
    iVar3 = menu_item_register((int)param_1->field_0x0,0x191009f);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar13 = 0xff;
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[0x2a]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x19100a1);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    uVar10 = get_setting_by_index((int)param_1,6);
    if ((*(uint8_t *)0x10597a7d/*ROM*/) == uVar10) {
      iVar13 = 0;
    }
    if ((*(uint8_t *)0x10597a7e/*ROM*/) == uVar10) {
      iVar13 = 1;
    }
    if ((*(uint8_t *)0x10597a7f/*ROM*/) == uVar10) {
      iVar13 = 2;
    }
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[iVar13 + 0x29]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    frame_.auStack_e0[0x2c] = 0x19100a2;
    frame_.auStack_e0[0x2d] = 0x19100a3;
    frame_.auStack_e0[0x2e] = 0x19100a4;
    iVar3 = menu_item_register((int)param_1->field_0x0,0x19100a2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar13 = 0xff;
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[0x2d]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x19100a4);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    uVar10 = get_setting_by_index((int)param_1,7);
    if ((*(uint8_t *)0x10597a80/*ROM*/) == uVar10) {
      iVar13 = 0;
    }
    if ((*(uint8_t *)0x10597a81/*ROM*/) == uVar10) {
      iVar13 = 1;
    }
    if ((*(uint8_t *)0x10597a82/*ROM*/) == uVar10) {
      iVar13 = 2;
    }
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[iVar13 + 0x2c]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    frame_.auStack_e0[0x2f] = 0x19100a5;
    frame_.auStack_e0[0x30] = 0x19100a6;
    iVar3 = menu_item_register((int)param_1->field_0x0,0x19100a5);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x19100a6);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    uVar10 = get_setting_by_index((int)param_1,8);
    iVar3 = 0xff;
    if ((*(uint8_t *)0x10597a83/*ROM*/) == uVar10) {
      iVar3 = 0;
    }
    if ((*(uint8_t *)0x10597a84/*ROM*/) == uVar10) {
      iVar3 = 1;
    }
    iVar3 = menu_item_register((int)param_1->field_0x0,frame_.auStack_e0[iVar3 + 0x2f]);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    iVar3 = get_setting_by_index((int)param_1,8);
    if (iVar3 == 0) {
      iVar3 = 9;
    }
    else {
      iVar3 = 10;
    }
    uVar10 = get_setting_by_index((int)param_1,iVar3);
    map_byte_to_index_and_call_103f1a54(param_1,uVar10);
  }
  return 0;
}
