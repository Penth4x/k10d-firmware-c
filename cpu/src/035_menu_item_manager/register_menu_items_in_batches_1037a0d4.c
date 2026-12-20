/* @k10d register_menu_items_in_batches_1037a0d4 @ 0x1037a0d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Repeatedly fetches an object via a helper and invokes a virtual method on it, clearing
 *   a byte in the first pass.
 * summary:
 *   The function loops six times, calling menu_item_register to obtain an object pointer
 *   and invoking virtual slot 1 (offset 0xc) with argument 0. In the first loop, it also
 *   writes 0 to a byte array at param_1+0x34. It then performs 20 additional single
 *   invocations of the same virtual call pattern. The specific role of menu_item_register
 *   and the virtual method is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void register_menu_items_in_batches_1037a0d4(cls_10558830 *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = 0;
  if (0 < (int)param_1->field_0x64) {
    uVar3 = 0x3010014;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      ((uint8_t *)((uint8_t *)param_1 + 0x34))[iVar2] = 0;
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x64);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x64) {
    uVar3 = 0x3010026;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x64);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x64) {
    uVar3 = 0x3010041;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x64);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x64) {
    uVar3 = 0x301006e;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x64);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x64) {
    uVar3 = 0x3010077;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x64);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x64) {
    uVar3 = 0x3010080;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x64);
  }
  iVar2 = menu_item_register((int)param_1,0x3010089);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x301008a);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x301008b);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x301008c);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x301008d);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x301008e);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x301008f);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x3010090);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x3010091);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x3010092);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x3010093);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x301009d);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x301009e);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x301009f);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30100a0);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  return;
}
