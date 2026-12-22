/* @k10d build_menu_items_for_mode_103efe12 @ 0x103efe12
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 086_exposure_mode_menu (unit names are model-proposed)
 * purpose:
 *   Resets UI objects and configures their layout/visibility based on mode state and
 *   settings.
 * summary:
 *   The function resets a series of objects via virtual calls (slot 1) with argument 0. It
 *   reads settings 0xb3 and 0xb2 and calls map_mode_index_to_code_1045b524 to determine a
 *   mode state. Depending on this state (2, 6-8, or other) and the setting values, it
 *   configures objects (via alloc_two_word_pair_1045bc2e and virtual slot 2 calls) with
 *   specific sizes and offsets, adjusting the layout for different modes.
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
#include "ui_screen_base.h"

/* WARNING: Instruction at (ram,0x103f00ee) overlaps instruction at (ram,0x103f00ec)
    */

void build_menu_items_for_mode_103efe12(cls_10597b5c *_self_p1)

{
  int *param_1 = (int *)(void *)_self_p1;
  short sVar1;
  uint uVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint32_t uVar7;
  int iVar8;
  uint32_t uVar9;
  int iVar10;
  ushort uVar11;
  uint uVar12;
  uint8_t *puVar13;
  /* stock frame offsets 0x144..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_144[4];
    uint8_t pad_0_[16];
    uint uStack_130;
    int iStack_12c;
    uint8_t pad_1_[104];
    uint auStack_c0[28];
    uint32_t auStack_50[2];
    uint32_t auStack_48[2];
    uint32_t auStack_40[2];
    uint32_t auStack_38[2];
    uint32_t auStack_30[2];
    uint32_t auStack_28[2];
    uint32_t auStack_20[2];
    uint32_t auStack_18[2];
    uint32_t auStack_10[2];
  } frame_;
  puVar13 = frame_.auStack_144;
  iVar6 = cpucom_cam_ctrl_mgr_instance();
  cpucom_cam_ctrl_write_exposure_settings((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(iVar6 + 4)),param_1[2]);
  uVar12 = 0xff;
  uVar7 = get_or_init_heap_block();
  sVar3 = 0;
  frame_.auStack_c0[0] = 0x1910050;
  frame_.auStack_c0[1] = 0x1910051;
  frame_.auStack_c0[2] = 0x1910052;
  frame_.auStack_c0[3] = 0x1910053;
  frame_.auStack_c0[4] = 0x1910054;
  frame_.auStack_c0[5] = 0x1910055;
  frame_.auStack_c0[6] = 0x1910056;
  frame_.auStack_c0[7] = 0x1910057;
  frame_.auStack_c0[8] = 0x1910058;
  frame_.auStack_c0[9] = 0x1910059;
  frame_.auStack_c0[10] = 0x191005a;
  frame_.auStack_c0[0xb] = 0x191005b;
  frame_.auStack_c0[0xc] = 0x191005c;
  frame_.auStack_c0[0xd] = 0x191005d;
  frame_.auStack_c0[0xe] = 0x191005e;
  frame_.auStack_c0[0xf] = 0x191005f;
  frame_.auStack_c0[0x10] = 0x1910060;
  frame_.auStack_c0[0x11] = 0x1910061;
  frame_.auStack_c0[0x12] = 0x1910062;
  frame_.auStack_c0[0x13] = 0x1910063;
  frame_.auStack_c0[0x14] = 0x1910064;
  frame_.auStack_c0[0x15] = 0x1910065;
  frame_.auStack_c0[0x16] = 0x1910066;
  frame_.auStack_c0[0x17] = 0x1910067;
  frame_.auStack_c0[0x18] = 0x1910068;
  frame_.auStack_c0[0x19] = 0x1910069;
  iVar6 = 0xc;
  frame_.iStack_12c = 0;
  do {
    iVar8 = menu_item_register(*param_1,*(uint *)((int)frame_.auStack_c0 + frame_.iStack_12c));
    (((vtbl_entry*)(*(int *)(iVar8 + 0xc)))[1].fn)(iVar8 + *(short *)(*(int *)(iVar8 + 0xc) + 8),0);
    iVar8 = menu_item_register(*param_1,*(uint *)((int)frame_.auStack_c0 + frame_.iStack_12c + 4));
    (((vtbl_entry*)(*(int *)(iVar8 + 0xc)))[1].fn)(iVar8 + *(short *)(*(int *)(iVar8 + 0xc) + 8),0);
    frame_.iStack_12c = frame_.iStack_12c + 8;
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  iVar6 = menu_item_register(*param_1,0x191004f);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
  iVar6 = menu_item_register(*param_1,0x191004e);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
  iVar6 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1[2]),0xb3);
  uVar9 = get_setting_by_index((int)param_1,0x48);
  iVar8 = map_mode_index_to_code_1045b524(uVar7,uVar9);
  iVar10 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1[2]),0xb2);
  if (iVar8 == 2) {
    iVar8 = get_setting_by_index((int)param_1,0x4d);
    puVar13[3] = (char)uVar9;
    uVar11 = lookup_two_byte_table_entry_1045a74a(uVar7,iVar8,iVar6,iVar10,puVar13[3]);
    uVar5 = 0;
    iVar6 = 0xc;
    do {
      if ((ushort)DAT_10597a34[uVar5] == (uVar11 & 0xff)) {
        uVar12 = uVar5 & 0xff;
      }
      if ((ushort)DAT_10597a35[uVar5] == (uVar11 & 0xff)) {
        uVar12 = uVar5 + 1 & 0xff;
      }
      iVar6 = iVar6 + -1;
      uVar5 = uVar5 + 2;
    } while (-1 < iVar6);
    iVar6 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
    iVar8 = *(int *)(iVar6 + 0xc);
    sVar3 = *(short *)(iVar8 + 0x10);
    uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_c0 + 0x1a), 0x68, 0xf0));
    (((vtbl_entry*)(iVar8))[2].fn)(sVar3 + iVar6,uVar7);
    gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_c0 + 0x1a), 2);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
  }
  else if (((iVar8 == 6) || (iVar8 == 7)) || (iVar8 == 8)) {
    if (iVar6 == 0) {
      uVar5 = get_setting_by_index((int)param_1,0x18);
      if (uVar5 == 0) {
        uVar5 = get_setting_by_index((int)param_1,0x19);
      }
      uVar2 = 0;
      iVar6 = 0xc;
      do {
        if (DAT_10597a34[uVar2] == uVar5) {
          uVar12 = uVar2 & 0xff;
        }
        if (DAT_10597a35[uVar2] == uVar5) {
          uVar12 = uVar2 + 1 & 0xff;
        }
        iVar6 = iVar6 + -1;
        uVar2 = uVar2 + 2;
      } while (-1 < iVar6);
      iVar6 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
      iVar8 = *(int *)(iVar6 + 0xc);
      sVar3 = *(short *)(iVar8 + 0x10);
      uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_50, 0x68, 0xf0));
      (((vtbl_entry*)(iVar8))[2].fn)(sVar3 + iVar6,uVar7);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_50, 2);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    }
    else if (iVar6 == 1) {
      if (iVar10 == 1) {
        uVar5 = get_setting_by_index((int)param_1,0x1b);
        if (uVar5 == 0) {
          uVar5 = get_setting_by_index((int)param_1,0x1c);
        }
        uVar2 = 0;
        iVar6 = 0xc;
        do {
          if (DAT_10597a34[uVar2] == uVar5) {
            uVar12 = uVar2 & 0xff;
          }
          if (DAT_10597a35[uVar2] == uVar5) {
            uVar12 = uVar2 + 1 & 0xff;
          }
          iVar6 = iVar6 + -1;
          uVar2 = uVar2 + 2;
        } while (-1 < iVar6);
        iVar6 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
        iVar8 = *(int *)(iVar6 + 0xc);
        sVar3 = *(short *)(iVar8 + 0x10);
        uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_48, 0x68, 0xf0));
        (((vtbl_entry*)(iVar8))[2].fn)(sVar3 + iVar6,uVar7);
        gui_point_delete((GuiPoint *)(void *)frame_.auStack_48, 2);
        (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
      }
      else if (iVar10 == 0) {
        uVar5 = get_setting_by_index((int)param_1,0x1e);
        if (uVar5 == 0) {
          uVar5 = get_setting_by_index((int)param_1,0x1f);
        }
        uVar2 = 0;
        iVar6 = 0xc;
        do {
          if (DAT_10597a34[uVar2] == uVar5) {
            uVar12 = uVar2 & 0xff;
          }
          if (DAT_10597a35[uVar2] == uVar5) {
            uVar12 = uVar2 + 1 & 0xff;
          }
          iVar6 = iVar6 + -1;
          uVar2 = uVar2 + 2;
        } while (-1 < iVar6);
        iVar8 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
        iVar6 = *(int *)(iVar8 + 0xc);
        sVar3 = *(short *)(iVar6 + 0x10);
        uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_40, 0x68, 0xf0));
        (((vtbl_entry*)(iVar6))[2].fn)(sVar3 + iVar8,uVar7);
        gui_point_delete((GuiPoint *)(void *)frame_.auStack_40, 2);
        (((vtbl_entry*)(*(int *)(iVar8 + 0xc)))[1].fn)(iVar8 + *(short *)(*(int *)(iVar8 + 0xc) + 8),1);
      }
    }
  }
  else if (iVar6 == 0) {
    uVar5 = get_setting_by_index((int)param_1,0x18);
    if (uVar5 == 0) {
      iVar6 = menu_item_register(*param_1,0x191004e);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
      uVar2 = get_setting_by_index((int)param_1,0x19);
      uVar5 = 0;
      iVar6 = 0xc;
      do {
        if (((DAT_10597a34[uVar5] == uVar2) && (uVar12 = uVar5 & 0xff, 4 < (int)uVar5)) &&
           ((int)uVar5 < 0x12)) {
          sVar3 = sVar3 + 1;
        }
        uVar4 = uVar5 + 1;
        if (((DAT_10597a35[uVar5] == uVar2) && (uVar12 = uVar4 & 0xff, 4 < (int)uVar4)) &&
           ((int)uVar4 < 0x12)) {
          sVar3 = sVar3 + 1;
        }
        iVar6 = iVar6 + -1;
        uVar5 = uVar5 + 2;
      } while (-1 < iVar6);
      iVar8 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
      iVar6 = *(int *)(iVar8 + 0xc);
      sVar1 = *(short *)(iVar6 + 0x10);
      uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_38, 0xe0, 0xf0));
      (((vtbl_entry*)(iVar6))[2].fn)(sVar1 + iVar8,uVar7);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_38, 2);
      (((vtbl_entry*)(*(int *)(iVar8 + 0xc)))[1].fn)(iVar8 + *(short *)(*(int *)(iVar8 + 0xc) + 8),1);
      iVar8 = menu_item_register(*param_1,0x191004f);
      iVar6 = *(int *)(iVar8 + 0xc);
      sVar1 = *(short *)(iVar6 + 0x10);
      uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_38, 0x140 - (uint)(ushort)(sVar3 * 0x18), 0xf0));
      (((vtbl_entry*)(iVar6))[2].fn)(sVar1 + iVar8,uVar7);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_38, 2);
      (((vtbl_entry*)(*(int *)(iVar8 + 0xc)))[1].fn)(iVar8 + *(short *)(*(int *)(iVar8 + 0xc) + 8),1);
      uVar5 = get_setting_by_index((int)param_1,0x1a);
      uVar2 = 0;
      iVar6 = 0xc;
      do {
        if (DAT_10597a34[uVar2] == uVar5) {
          uVar12 = uVar2 & 0xff;
        }
        if (DAT_10597a35[uVar2] == uVar5) {
          uVar12 = uVar2 + 1 & 0xff;
        }
        iVar6 = iVar6 + -1;
        uVar2 = uVar2 + 2;
      } while (-1 < iVar6);
      iVar6 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
      iVar8 = *(int *)(iVar6 + 0xc);
      sVar1 = *(short *)(iVar8 + 0x10);
      uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_38, 0x158 - (uint)(ushort)(sVar3 * 0x18), 0xf0));
      (((vtbl_entry*)(iVar8))[2].fn)(sVar1 + iVar6,uVar7);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_38, 2);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    }
    else {
      uVar2 = 0;
      iVar6 = 0xc;
      do {
        if (DAT_10597a34[uVar2] == uVar5) {
          uVar12 = uVar2 & 0xff;
        }
        if (DAT_10597a35[uVar2] == uVar5) {
          uVar12 = uVar2 + 1 & 0xff;
        }
        iVar6 = iVar6 + -1;
        uVar2 = uVar2 + 2;
      } while (-1 < iVar6);
      iVar6 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
      iVar8 = *(int *)(iVar6 + 0xc);
      sVar3 = *(short *)(iVar8 + 0x10);
      uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_30, 0x68, 0xf0));
      (((vtbl_entry*)(iVar8))[2].fn)(sVar3 + iVar6,uVar7);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_30, 2);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    }
  }
  else if (iVar6 == 1) {
    if (iVar10 == 1) {
      uVar5 = get_setting_by_index((int)param_1,0x1b);
      if (uVar5 == 0) {
        iVar6 = menu_item_register(*param_1,0x191004e);
        (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
        uVar2 = get_setting_by_index((int)param_1,0x1c);
        uVar5 = 0;
        iVar6 = 0xc;
        do {
          if (((DAT_10597a34[uVar5] == uVar2) && (uVar12 = uVar5 & 0xff, 4 < (int)uVar5))
             && ((int)uVar5 < 0x12)) {
            sVar3 = sVar3 + 1;
          }
          uVar4 = uVar5 + 1;
          if (((DAT_10597a35[uVar5] == uVar2) && (uVar12 = uVar4 & 0xff, 4 < (int)uVar4))
             && ((int)uVar4 < 0x12)) {
            sVar3 = sVar3 + 1;
          }
          iVar6 = iVar6 + -1;
          uVar5 = uVar5 + 2;
        } while (-1 < iVar6);
        iVar8 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
        iVar6 = *(int *)(iVar8 + 0xc);
        sVar1 = *(short *)(iVar6 + 0x10);
        uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_28, 0xe0, 0xf0));
        (((vtbl_entry*)(iVar6))[2].fn)(sVar1 + iVar8,uVar7);
        gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
        (((vtbl_entry*)(*(int *)(iVar8 + 0xc)))[1].fn)(iVar8 + *(short *)(*(int *)(iVar8 + 0xc) + 8),1);
        iVar8 = menu_item_register(*param_1,0x191004f);
        iVar6 = *(int *)(iVar8 + 0xc);
        sVar1 = *(short *)(iVar6 + 0x10);
        uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_28, 0x140 - (uint)(ushort)(sVar3 * 0x18), 0xf0));
        (((vtbl_entry*)(iVar6))[2].fn)(sVar1 + iVar8,uVar7);
        gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
        (((vtbl_entry*)(*(int *)(iVar8 + 0xc)))[1].fn)(iVar8 + *(short *)(*(int *)(iVar8 + 0xc) + 8),1);
        uVar5 = get_setting_by_index((int)param_1,0x1d);
        frame_.uStack_130 = 0;
        iVar6 = 0xc;
        do {
          if (DAT_10597a34[frame_.uStack_130] == uVar5) {
            uVar12 = frame_.uStack_130 & 0xff;
          }
          if (DAT_10597a35[frame_.uStack_130] == uVar5) {
            uVar12 = frame_.uStack_130 + 1 & 0xff;
          }
          frame_.uStack_130 = frame_.uStack_130 + 2;
          iVar6 = iVar6 + -1;
        } while (-1 < iVar6);
        iVar6 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
        iVar8 = *(int *)(iVar6 + 0xc);
        sVar1 = *(short *)(iVar8 + 0x10);
        uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_28, 0x158 - (uint)(ushort)(sVar3 * 0x18), 0xf0));
        (((vtbl_entry*)(iVar8))[2].fn)(sVar1 + iVar6,uVar7);
        gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
        (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
      }
      else {
        uVar2 = 0;
        iVar6 = 0xc;
        do {
          if (DAT_10597a34[uVar2] == uVar5) {
            uVar12 = uVar2 & 0xff;
          }
          if (DAT_10597a35[uVar2] == uVar5) {
            uVar12 = uVar2 + 1 & 0xff;
          }
          iVar6 = iVar6 + -1;
          uVar2 = uVar2 + 2;
        } while (-1 < iVar6);
        iVar6 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
        iVar8 = *(int *)(iVar6 + 0xc);
        sVar3 = *(short *)(iVar8 + 0x10);
        uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_20, 0x68, 0xf0));
        (((vtbl_entry*)(iVar8))[2].fn)(sVar3 + iVar6,uVar7);
        gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
        (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
      }
    }
    else if (iVar10 == 0) {
      uVar5 = get_setting_by_index((int)param_1,0x1e);
      if (uVar5 == 0) {
        iVar6 = menu_item_register(*param_1,0x191004e);
        (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
        uVar2 = get_setting_by_index((int)param_1,0x1f);
        uVar5 = 0;
        iVar6 = 0xc;
        do {
          if (((DAT_10597a34[uVar5] == uVar2) && (uVar12 = uVar5 & 0xff, 4 < (int)uVar5))
             && ((int)uVar5 < 0x12)) {
            sVar3 = sVar3 + 1;
          }
          uVar4 = uVar5 + 1;
          if (((DAT_10597a35[uVar5] == uVar2) && (uVar12 = uVar4 & 0xff, 4 < (int)uVar4))
             && ((int)uVar4 < 0x12)) {
            sVar3 = sVar3 + 1;
          }
          iVar6 = iVar6 + -1;
          uVar5 = uVar5 + 2;
        } while (-1 < iVar6);
        iVar8 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
        iVar6 = *(int *)(iVar8 + 0xc);
        sVar1 = *(short *)(iVar6 + 0x10);
        uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, 0xe0, 0xf0));
        (((vtbl_entry*)(iVar6))[2].fn)(sVar1 + iVar8,uVar7);
        gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
        (((vtbl_entry*)(*(int *)(iVar8 + 0xc)))[1].fn)(iVar8 + *(short *)(*(int *)(iVar8 + 0xc) + 8),1);
        iVar8 = menu_item_register(*param_1,0x191004f);
        iVar6 = *(int *)(iVar8 + 0xc);
        sVar1 = *(short *)(iVar6 + 0x10);
        uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, 0x140 - (uint)(ushort)(sVar3 * 0x18), 0xf0));
        (((vtbl_entry*)(iVar6))[2].fn)(sVar1 + iVar8,uVar7);
        gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
        (((vtbl_entry*)(*(int *)(iVar8 + 0xc)))[1].fn)(iVar8 + *(short *)(*(int *)(iVar8 + 0xc) + 8),1);
        uVar5 = get_setting_by_index((int)param_1,0x20);
        uVar2 = 0;
        iVar6 = 0xc;
        do {
          if (DAT_10597a34[uVar2] == uVar5) {
            uVar12 = uVar2 & 0xff;
          }
          if (DAT_10597a35[uVar2] == uVar5) {
            uVar12 = uVar2 + 1 & 0xff;
          }
          iVar6 = iVar6 + -1;
          uVar2 = uVar2 + 2;
        } while (-1 < iVar6);
        iVar6 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
        iVar8 = *(int *)(iVar6 + 0xc);
        sVar1 = *(short *)(iVar8 + 0x10);
        uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, 0x158 - (uint)(ushort)(sVar3 * 0x18), 0xf0));
        (((vtbl_entry*)(iVar8))[2].fn)(sVar1 + iVar6,uVar7);
        gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
        (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
      }
      else {
        uVar2 = 0;
        iVar6 = 0xc;
        do {
          if (DAT_10597a34[uVar2] == uVar5) {
            uVar12 = uVar2 & 0xff;
          }
          if (DAT_10597a35[uVar2] == uVar5) {
            uVar12 = uVar2 + 1 & 0xff;
          }
          iVar6 = iVar6 + -1;
          uVar2 = uVar2 + 2;
        } while (-1 < iVar6);
        iVar6 = menu_item_register(*param_1,frame_.auStack_c0[uVar12]);
        iVar8 = *(int *)(iVar6 + 0xc);
        sVar3 = *(short *)(iVar8 + 0x10);
        uVar7 = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, 0x68, 0xf0));
        (((vtbl_entry*)(iVar8))[2].fn)(sVar3 + iVar6,uVar7);
        gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
        (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
      }
    }
  }
  return;
}
