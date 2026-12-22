/* @k10d render_menu_item_labels @ 0x103b07c6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 049_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Reads two state values from an object, selects string constants by index, and writes
 *   them to two display objects.
 * summary:
 *   The function retrieves state values from an object at offset 0x28 using
 *   get_setting_by_mode_flag_104f07f4 and get_setting_by_index_and_mode. It uses these
 *   values to select specific string constants from two tables (DAT_10565dc0..DAT_10565df8
 *   and DAT_10565dfc..DAT_10565e34) and writes them to objects obtained via
 *   menu_item_register using gui_glyph_text_draw. It also calls read_setting_by_index to update
 *   internal state and conditionally triggers virtual method calls on the objects if
 *   certain status conditions are met.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"
#include "shooting_ctrl_ops_a.h"
#include "shooting_ctrl_ops_b.h"

void render_menu_item_labels(void *param_1)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  uint32_t uVar_setting;
  uint32_t uVar4;
  void *pvVar5;
  void *pvVar6;
  uint uVar7;
  int iVar8;
  
  iVar1 = get_setting_by_mode_flag_104f07f4(*(int *)((int)param_1 + 0x28));
  iVar8 = (int)param_1 + 8;
  iVar2 = menu_item_register(iVar8,0x20a000e);
  uVar7 = 0;
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  switch(iVar1) {
  case 0:
    uVar7 = 0x20a0040;
    break;
  case 1:
    uVar7 = 0x20a0041;
    break;
  case 2:
    uVar7 = 0x20a0042;
    break;
  case 3:
    uVar7 = 0x20a0043;
    break;
  case 4:
    uVar7 = 0x20a0044;
    break;
  case 5:
    uVar7 = 0x20a0045;
    break;
  case 6:
    uVar7 = 0x20a0046;
    break;
  case 7:
    uVar7 = 0x20a0047;
    break;
  case 8:
    uVar7 = 0x20a0048;
    break;
  case 9:
  case 10:
  case 0xb:
    uVar7 = 0x20a0049;
    break;
  case 0xc:
  case 0xd:
  case 0xe:
    iVar1 = get_setting_by_mode_index_104f0e20(*(int *)((int)param_1 + 0x28),iVar1);
    if (iVar1 == 0x58) {
      uVar7 = 0x20a004b;
    }
    else {
      pvVar5 = (void *)menu_item_register(iVar8,0x20a004a);
      pbVar3 = (byte *)select_and_copy_rodata_entry(*(uint32_t *)((int)param_1 + 0x28),iVar1,(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
      gui_glyph_text_draw(pvVar5,pbVar3);
      uVar7 = 0x20a004a;
    }
  default:
    break;
  }
  iVar1 = menu_item_register(iVar8,uVar7);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  iVar1 = *(int *)((int)param_1 + 0x28);
  uVar7 = get_setting_by_mode_flag_104f07f4(iVar1);
  uVar_setting = read_setting_by_index(iVar1,uVar7);
  iVar1 = *(int *)((int)param_1 + 0x28);
  uVar7 = get_setting_by_mode_flag_104f07f4(iVar1);
  uVar4 = get_setting_by_index_and_mode(iVar1,uVar7);
  pvVar5 = (void *)menu_item_register(iVar8,0x20a004c);
  pvVar6 = (void *)menu_item_register(iVar8,0x20a004d);
  switch(uVar_setting) {
  case 0:
    pbVar3 = &DAT_10565dc0/*ROM*/;
    break;
  case 1:
    pbVar3 = &DAT_10565dc4/*ROM*/;
    break;
  case 2:
    pbVar3 = &DAT_10565dc8/*ROM*/;
    break;
  case 3:
    pbVar3 = &DAT_10565dcc/*ROM*/;
    break;
  case 4:
    pbVar3 = &DAT_10565dd0/*ROM*/;
    break;
  case 5:
    pbVar3 = &DAT_10565dd4/*ROM*/;
    break;
  case 6:
    pbVar3 = &DAT_10565dd8/*ROM*/;
    break;
  case 7:
    pbVar3 = &DAT_10565ddc/*ROM*/;
    break;
  case 8:
    pbVar3 = &DAT_10565de0/*ROM*/;
    break;
  case 9:
    pbVar3 = &DAT_10565de4/*ROM*/;
    break;
  case 10:
    pbVar3 = &DAT_10565de8/*ROM*/;
    break;
  case 0xb:
    pbVar3 = &DAT_10565dec/*ROM*/;
    break;
  case 0xc:
    pbVar3 = &DAT_10565df0/*ROM*/;
    break;
  case 0xd:
    pbVar3 = &DAT_10565df4/*ROM*/;
    break;
  case 0xe:
    pbVar3 = &DAT_10565df8/*ROM*/;
    break;
  default:
    goto code_r0x103b09e4;
  }
  gui_glyph_text_draw(pvVar5,pbVar3);
code_r0x103b09e4:
  switch(uVar4) {
  case 0:
    pbVar3 = &DAT_10565dfc/*ROM*/;
    break;
  case 1:
    pbVar3 = &DAT_10565e00/*ROM*/;
    break;
  case 2:
    pbVar3 = &DAT_10565e04/*ROM*/;
    break;
  case 3:
    pbVar3 = &DAT_10565e08/*ROM*/;
    break;
  case 4:
    pbVar3 = &DAT_10565e0c/*ROM*/;
    break;
  case 5:
    pbVar3 = &DAT_10565e10/*ROM*/;
    break;
  case 6:
    pbVar3 = &DAT_10565e14/*ROM*/;
    break;
  case 7:
    pbVar3 = &DAT_10565e18/*ROM*/;
    break;
  case 8:
    pbVar3 = &DAT_10565e1c/*ROM*/;
    break;
  case 9:
    pbVar3 = &DAT_10565e20/*ROM*/;
    break;
  case 10:
    pbVar3 = &DAT_10565e24/*ROM*/;
    break;
  case 0xb:
    pbVar3 = &DAT_10565e28/*ROM*/;
    break;
  case 0xc:
    pbVar3 = &DAT_10565e2c/*ROM*/;
    break;
  case 0xd:
    pbVar3 = &DAT_10565e30/*ROM*/;
    break;
  case 0xe:
    pbVar3 = &DAT_10565e34/*ROM*/;
    break;
  default:
    goto switchD_103b09f0_default;
  }
  gui_glyph_text_draw(pvVar6,pbVar3);
switchD_103b09f0_default:
  iVar1 = get_setting_by_mode_flag_104f07f4(*(int *)((int)param_1 + 0x28));
  if ((iVar1 != 0) || (iVar1 = check_setting_0xbb_is_one(*(uint32_t *)((int)param_1 + 0x28)), iVar1 != 0)) {
    (((vtbl_entry*)(*(int *)((int)pvVar5 + 0xc)))[1].fn)
              ((int)*(short *)(*(int *)((int)pvVar5 + 0xc) + 8) + (int)pvVar5,1);
    (((vtbl_entry*)(*(int *)((int)pvVar6 + 0xc)))[1].fn)
              ((int)*(short *)(*(int *)((int)pvVar6 + 0xc) + 8) + (int)pvVar6,1);
  }
  return;
}
