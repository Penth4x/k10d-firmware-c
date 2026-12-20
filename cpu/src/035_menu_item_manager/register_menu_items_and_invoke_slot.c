/* @k10d register_menu_items_and_invoke_slot @ 0x1038726a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Fetches objects via a helper and invokes a virtual method on each, clearing a byte in
 *   the first pass.
 * summary:
 *   The function loops three times over a count stored at param_1+0x88, calling
 *   menu_item_register to obtain an object pointer and invoking virtual slot 2 (offset 0xc)
 *   with argument 0. The first loop additionally writes 0 to a byte array at param_1+0x58.
 *   It then performs nine additional single fetch-and-invoke operations. The specific
 *   subsystem is not identifiable from the available callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void register_menu_items_and_invoke_slot(cls_10559448 *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = 0;
  if (0 < (int)param_1->field_0x88) {
    uVar3 = 0x30c0014;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      ((uint8_t *)&param_1->field_0x58)[iVar2] = 0;
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x88);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x88) {
    uVar3 = 0x30c0026;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x88);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x88) {
    uVar3 = 0x30c0041;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x88);
  }
  iVar2 = menu_item_register((int)param_1,0x30c0053);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30c0054);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30c0055);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30c0056);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30c0057);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30c0058);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30c0059);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30c005a);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30c005b);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  return;
}
