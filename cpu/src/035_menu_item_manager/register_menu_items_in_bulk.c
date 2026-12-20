/* @k10d register_menu_items_in_bulk @ 0x10375b22
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Iterates through a collection and invokes a virtual method with argument 0 on each
 *   item.
 * summary:
 *   The function reads a count from offset 0x68 of the input object. It repeatedly calls
 *   menu_item_register to retrieve an item pointer and then performs a virtual call (slot
 *   2) with an argument of 0. The first loop also clears a byte at offset 0x34 plus the
 *   loop index. The remaining loops and final sequence of calls perform the same virtual
 *   invocation without additional side effects.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void register_menu_items_in_bulk(cls_10558568 *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = 0;
  if (0 < (int)param_1->field_0x68) {
    uVar3 = 0x3020022;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      ((uint8_t *)&param_1->field_0x34)[iVar2] = 0;
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x68);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x68) {
    uVar3 = 0x3020042;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x68);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x68) {
    uVar3 = 0x3020072;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x68);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x68) {
    uVar3 = 0x30200c2;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x68);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x68) {
    uVar3 = 0x30200d2;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x68);
  }
  iVar2 = 0;
  if (0 < (int)param_1->field_0x68) {
    uVar3 = 0x30200e2;
    do {
      iVar1 = menu_item_register((int)param_1,uVar3);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      iVar2 = iVar2 + 1;
      uVar3 = uVar3 + 1;
    } while (iVar2 < (int)param_1->field_0x68);
  }
  iVar2 = menu_item_register((int)param_1,0x30200f2);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30200f3);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30200f4);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30200f5);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30200f6);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30200f7);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30200f8);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30200f9);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30200fa);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30200fb);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x30200fc);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x3020106);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x3020107);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x3020108);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1,0x3020109);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  return;
}
