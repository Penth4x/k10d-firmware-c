/* @k10d register_menu_item_groups @ 0x103819a4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on a sequence of objects and clears specific state bytes and a
 *   32-bit field.
 * summary:
 *   The function repeatedly calls menu_item_register to obtain object pointers and invokes
 *   a virtual method (slot 3) on each with a zero argument. It also zeroes three bytes at
 *   offset 0xa2 and a 32-bit value at offset 0x5c of the input parameter. The specific
 *   subsystem or object type is not identifiable from the provided pseudocode and single
 *   unnamed callee.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void register_menu_item_groups(cls_10558e74 *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iStack_c;
  
  iVar3 = 1;
  uVar2 = 0x3080008;
  do {
    iVar1 = menu_item_register((int)param_1,uVar2);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register((int)param_1,uVar2 + 1);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register((int)param_1,uVar2 + 2);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar3 = iVar3 + -1;
    uVar2 = uVar2 + 3;
  } while (-1 < iVar3);
  iVar3 = 0;
  iStack_c = 1;
  uVar2 = 0x308001a;
  do {
    iVar1 = menu_item_register((int)param_1,uVar2);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    ((uint8_t *)&param_1[1] + 0x35)[iVar3] = 0;
    iVar1 = menu_item_register((int)param_1,uVar2 + 1);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    ((uint8_t *)&param_1[1] + 0x36)[iVar3] = 0;
    iVar1 = menu_item_register((int)param_1,uVar2 + 2);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    ((uint8_t *)&param_1[1] + 0x37)[iVar3] = 0;
    iVar3 = iVar3 + 3;
    uVar2 = uVar2 + 3;
    iStack_c = iStack_c + -1;
  } while (-1 < iStack_c);
  iVar3 = 1;
  uVar2 = 0x3080026;
  do {
    iVar1 = menu_item_register((int)param_1,uVar2);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register((int)param_1,uVar2 + 1);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register((int)param_1,uVar2 + 2);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar3 = iVar3 + -1;
    uVar2 = uVar2 + 3;
  } while (-1 < iVar3);
  iVar3 = 1;
  uVar2 = 0x3080038;
  do {
    iVar1 = menu_item_register((int)param_1,uVar2);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register((int)param_1,uVar2 + 1);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register((int)param_1,uVar2 + 2);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar3 = iVar3 + -1;
    uVar2 = uVar2 + 3;
  } while (-1 < iVar3);
  iVar3 = 1;
  uVar2 = 0x3080044;
  do {
    iVar1 = menu_item_register((int)param_1,uVar2);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register((int)param_1,uVar2 + 1);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register((int)param_1,uVar2 + 2);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar3 = iVar3 + -1;
    uVar2 = uVar2 + 3;
  } while (-1 < iVar3);
  iVar3 = menu_item_register((int)param_1,0x3080050);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  iVar3 = menu_item_register((int)param_1,0x3080051);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  iVar3 = menu_item_register((int)param_1,0x3080052);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  iVar3 = menu_item_register((int)param_1,0x3080053);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  iVar3 = menu_item_register((int)param_1,0x3080056);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  param_1->field_0x5c = 0;
  return;
}
