/* @k10d get_menu_item_by_setting @ 0x103e6ce6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 083_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Resolves a camera setting ID to its current option index by comparing the stored value
 *   against known constants.
 * summary:
 *   The function takes a setting ID (param_2) and a context object (param_1). It first
 *   performs two virtual calls via menu_item_register, likely for notification or state
 *   synchronization. It then branches on the setting ID (0x185001c, 0x185001d, or
 *   0x1850023). For each valid ID, it calls setting_get to retrieve the current value and
 *   compares it against a series of global constants (bRam1059720c-f, etc.) to determine
 *   the active option index (0-3 or 0-1). It returns the corresponding option ID from a
 *   local array. If the ID is not recognized, it returns 0x185000f.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"
#include "ui_screen_base.h"

uint32_t get_menu_item_by_setting(cls_10597214 *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint32_t *puVar3;
  int tbl_len;
  uint32_t auStack_28[8];
  
  iVar1 = menu_item_register((int)param_1->field_0x0,0x185000b);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register((int)param_1->field_0x0,0x185000c);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  if (param_2 == 0x185001c) {
    auStack_28[0] = 0x1850012;
    auStack_28[1] = 0x1850014;
    auStack_28[2] = 0x1850016;
    auStack_28[3] = 0x1850018;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x73);
    iVar1 = 0xff;
    if (bRam1059720c == uVar2) {
      iVar1 = 0;
    }
    if (bRam1059720d == uVar2) {
      iVar1 = 1;
    }
    if (bRam1059720e == uVar2) {
      iVar1 = 2;
    }
    if (bRam1059720f == uVar2) {
      iVar1 = 3;
    }
    puVar3 = &auStack_28[0];
    tbl_len = 4;
  }
  else if (param_2 == 0x185001d) {
    auStack_28[4] = 0x1850020;
    auStack_28[5] = 0x185001f;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x74);
    iVar1 = 0xff;
    if (bRam10597210 == uVar2) {
      iVar1 = 0;
    }
    if (bRam10597211 == uVar2) {
      iVar1 = 1;
    }
    puVar3 = &auStack_28[4];
    tbl_len = 2;
  }
  else {
    if (param_2 != 0x1850023) {
      return 0x185000f;
    }
    auStack_28[6] = 0x1850026;
    auStack_28[7] = 0x1850025;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x75);
    iVar1 = 0xff;
    if (bRam10597212 == uVar2) {
      iVar1 = 0;
    }
    if (bRam10597213 == uVar2) {
      iVar1 = 1;
    }
    puVar3 = &auStack_28[6];
    tbl_len = 2;
  }
  return ((uint)iVar1 < (uint)tbl_len) ? puVar3[iVar1] : 0;
}
