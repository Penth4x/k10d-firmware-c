/* @k10d register_menu_items_with_settings @ 0x103efacc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 086_exposure_mode_menu (unit names are model-proposed)
 * purpose:
 *   Repeatedly calls virtual slot 2 of an object obtained via menu_item_register, passing 0
 *   or 1 as the second argument.
 * summary:
 *   The function calls menu_item_register(*param_1) to obtain an object pointer, then
 *   invokes virtual slot 2 (offset 0xc in the vtable) on that object with a this-adjustment
 *   and a second argument of 0, doing this 12 times. It then calls
 *   get_setting_by_index(param_1, 0xb) and branches on the return value (0-4) to call
 *   get_setting_by_index again with 0xc, 0xd, 0xe, or 0xf. Finally it calls the same
 *   virtual slot 2 with argument 1. The callees menu_item_register and get_setting_by_index
 *   are unnamed, so the subsystem is not determinable.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void register_menu_items_with_settings(cls_10597b5c *_self_p1)

{
  int *param_1 = (int *)(void *)_self_p1;
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint auStack_3c [13];
  
  auStack_3c[0] = 0x1910028;
  auStack_3c[1] = 0x1910029;
  auStack_3c[2] = 0x191002a;
  auStack_3c[3] = 0x191002b;
  iVar2 = menu_item_register(*param_1,0x1910028);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register(*param_1,auStack_3c[1]);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register(*param_1,auStack_3c[2]);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register(*param_1,0x191002b);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  auStack_3c[4] = 0x191002f;
  auStack_3c[5] = 0x1910030;
  auStack_3c[6] = 0x1910031;
  auStack_3c[7] = 0x1910032;
  auStack_3c[8] = 0x1910033;
  auStack_3c[9] = 0x1910034;
  iVar6 = 1;
  iVar2 = 0;
  do {
    iVar3 = menu_item_register(*param_1,*(uint *)((int)auStack_3c + iVar2 + 0x10));
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register(*param_1,*(uint *)((int)auStack_3c + iVar2 + 0x14));
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar3 = menu_item_register(*param_1,*(uint *)((int)auStack_3c + iVar2 + 0x18));
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    iVar6 = iVar6 + -1;
    iVar2 = iVar2 + 0xc;
  } while (-1 < iVar6);
  auStack_3c[10] = 0x191002c;
  auStack_3c[0xb] = 0x191002d;
  auStack_3c[0xc] = 0x191002e;
  iVar2 = menu_item_register(*param_1,0x191002c);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register(*param_1,auStack_3c[0xb]);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register(*param_1,0x191002e);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  uVar4 = get_setting_by_index((int)param_1,0xb);
  if (uVar4 == 0) {
    return;
  }
  iVar2 = 0xff;
  if ((*(uint8_t *)0x10597a22/*ROM*/) == uVar4) {
    iVar2 = 0;
  }
  if ((*(uint8_t *)0x10597a23/*ROM*/) == uVar4) {
    iVar2 = 1;
  }
  if ((*(uint8_t *)0x10597a24/*ROM*/) == uVar4) {
    iVar2 = 2;
  }
  if ((*(uint8_t *)0x10597a25/*ROM*/) == uVar4) {
    iVar2 = 3;
  }
  iVar2 = menu_item_register(*param_1,(uint)iVar2 < 4 ? auStack_3c[iVar2] : 0);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  if (uVar4 == 1) {
    uVar5 = get_setting_by_index((int)param_1,0xc);
    uVar1 = 0xff;
    uVar4 = 0;
    iVar2 = 1;
    do {
      if (*(byte *)(uVar4 + 0x10597a26/*ROM*/) == uVar5) {
        uVar1 = uVar4 & 0xff;
      }
      if (*(byte *)(uVar4 + 0x10597a27/*ROM*/) == uVar5) {
        uVar1 = uVar4 + 1 & 0xff;
      }
      if (*(byte *)(uVar4 + 0x10597a28/*ROM*/) == uVar5) {
        uVar1 = uVar4 + 2 & 0xff;
      }
      iVar2 = iVar2 + -1;
      uVar4 = uVar4 + 3;
    } while (-1 < iVar2);
    iVar2 = menu_item_register(*param_1,uVar1 < 6 ? auStack_3c[uVar1 + 4] : 0);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
    return;
  }
  if (uVar4 == 2) {
    iVar2 = 0xd;
  }
  else if (uVar4 == 3) {
    iVar2 = 0xe;
  }
  else {
    if (uVar4 != 4) goto LAB_103efdb8;
    iVar2 = 0xf;
  }
  uVar4 = get_setting_by_index((int)param_1,iVar2);
LAB_103efdb8:
  iVar2 = 0xff;
  if ((*(uint8_t *)0x10597a2c/*ROM*/) == uVar4) {
    iVar2 = 0;
  }
  if ((*(uint8_t *)0x10597a2d/*ROM*/) == uVar4) {
    iVar2 = 1;
  }
  if ((*(uint8_t *)0x10597a2e/*ROM*/) == uVar4) {
    iVar2 = 2;
  }
  iVar2 = menu_item_register(*param_1,(uint)iVar2 < 3 ? auStack_3c[iVar2 + 10] : 0);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  return;
}
