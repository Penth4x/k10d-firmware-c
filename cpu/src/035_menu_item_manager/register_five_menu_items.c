/* @k10d register_five_menu_items @ 0x1038e5d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves five object pointers and invokes a virtual method on each to set a boolean
 *   flag based on param_2.
 * summary:
 *   The function calls menu_item_register five times with param_1 to obtain object
 *   pointers. It then performs virtual calls (slot 2) on each object, passing a boolean
 *   value (1 or 0) as the second argument. When param_2 is 0, the first object is set to 1
 *   and the fifth to 0, while the middle three are set to 0. When param_2 is non-zero, the
 *   first four are set to 0 and the fifth is set to 1. The specific subsystem is not
 *   identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void register_five_menu_items(cls_10559e7c *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = menu_item_register((int)param_1,0x3130001);
  iVar2 = menu_item_register((int)param_1,0x3130013);
  iVar3 = menu_item_register((int)param_1,0x3130014);
  iVar4 = menu_item_register((int)param_1,0x3130015);
  iVar5 = menu_item_register((int)param_1,0x3130016);
  if (param_2 == 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar1 + 0xc) + 8) + iVar1,1);
    (((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar5 + 0xc) + 8) + iVar5,0);
  }
  else {
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar1 + 0xc) + 8) + iVar1,0);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar2 + 0xc) + 8) + iVar2,0);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3,0);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,0);
    (((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar5 + 0xc) + 8) + iVar5,1);
  }
  return;
}
