/* @k10d build_menu_with_setting_items @ 0x103f0bd8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 086_exposure_mode_menu (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on objects retrieved from a container, with conditional data
 *   writes based on a lookup value.
 * summary:
 *   The function repeatedly calls menu_item_register to obtain object pointers and invokes
 *   virtual method slot 2 (offset 0xc) on them. It performs this in three batches of five
 *   calls, followed by two more. It then queries get_setting_by_index with argument 0x21
 *   and compares the result against a table at 0x10597a55 to determine an index. Depending
 *   on this index (0xc, 0xd, or 0xe), it may write data from a table at 0x10597aaa to an
 *   object via menu_list_build before invoking the virtual method again with argument 1.
 *   Finally, it calls get_setting_by_index with values derived from the determined index
 *   and invokes the virtual method twice more.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void build_menu_with_setting_items(int *param_1)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uintptr_t sp;
  int iStack_c8;
  int iStack_c4;
  uint auStack_c0 [45];
  uint16_t uStack_a;
  
  uStack_a = 0;
  auStack_c0[0] = 0x191006c;
  auStack_c0[1] = 0x191006d;
  auStack_c0[2] = 0x191006e;
  auStack_c0[3] = 0x191006f;
  auStack_c0[4] = 0x1910070;
  auStack_c0[5] = 0x1910071;
  auStack_c0[6] = 0x1910072;
  auStack_c0[7] = 0x1910073;
  auStack_c0[8] = 0x1910074;
  auStack_c0[9] = 0x1910075;
  auStack_c0[10] = 0x1910075;
  auStack_c0[0xb] = 0x1910075;
  auStack_c0[0xc] = 0x1910075;
  auStack_c0[0xd] = 0x1910075;
  auStack_c0[0xe] = 0x1910075;
  iVar7 = 2;
  iVar6 = 0;
  do {
    iVar1 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6));
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 4));
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 8));
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0xc));
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x10));
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar7 = iVar7 + -1;
    iVar6 = iVar6 + 0x14;
  } while (-1 < iVar7);
  auStack_c0[0xf] = 0x1910076;
  auStack_c0[0x10] = 0x1910077;
  auStack_c0[0x11] = 0x1910078;
  auStack_c0[0x12] = 0x1910079;
  auStack_c0[0x13] = 0x191007a;
  auStack_c0[0x14] = 0x191007b;
  auStack_c0[0x15] = 0x191007c;
  auStack_c0[0x16] = 0x191007d;
  auStack_c0[0x17] = 0x191007e;
  auStack_c0[0x18] = 0x191007f;
  auStack_c0[0x19] = 0x1910080;
  auStack_c0[0x1a] = 0x1910081;
  auStack_c0[0x1b] = 0x1910082;
  auStack_c0[0x1c] = 0x1910083;
  auStack_c0[0x1d] = 0x1910084;
  iStack_c8 = 2;
  iVar6 = 0;
  do {
    iVar7 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x3c));
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
    iVar7 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x40));
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
    iVar7 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x44));
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
    iVar7 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x48));
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
    iVar7 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x4c));
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
    iVar6 = iVar6 + 0x14;
    iStack_c8 = iStack_c8 + -1;
  } while (-1 < iStack_c8);
  auStack_c0[0x1e] = 0x1910085;
  auStack_c0[0x1f] = 0x1910086;
  auStack_c0[0x20] = 0x1910087;
  auStack_c0[0x21] = 0x1910088;
  auStack_c0[0x22] = 0x1910089;
  auStack_c0[0x23] = 0x191008a;
  auStack_c0[0x24] = 0x191008b;
  auStack_c0[0x25] = 0x191008c;
  auStack_c0[0x26] = 0x191008d;
  auStack_c0[0x27] = 0x191008e;
  auStack_c0[0x28] = 0x191008f;
  auStack_c0[0x29] = 0x1910090;
  auStack_c0[0x2a] = 0x1910091;
  auStack_c0[0x2b] = 0x1910092;
  auStack_c0[0x2c] = 0x1910093;
  iStack_c4 = 2;
  iVar6 = 0;
  do {
    iVar7 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x78));
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
    iVar7 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x7c));
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
    iVar7 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x80));
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
    iVar7 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x84));
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
    iVar7 = menu_item_register(*param_1,*(uint *)((int)auStack_c0 + iVar6 + 0x88));
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
    iVar6 = iVar6 + 0x14;
    iStack_c4 = iStack_c4 + -1;
  } while (-1 < iStack_c4);
  iVar6 = menu_item_register(*param_1,0x1910094);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
  iVar6 = menu_item_register(*param_1,0x1910095);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
  uVar2 = get_setting_by_index((int)param_1,0x21);
  uVar8 = 0xff;
  uVar5 = 0;
  iVar6 = 2;
  do {
    if (*(byte *)(uVar5 + 0x10597a55/*ROM*/) == uVar2) {
      uVar8 = uVar5 & 0xff;
    }
    if (*(byte *)(uVar5 + 0x10597a56/*ROM*/) == uVar2) {
      uVar8 = uVar5 + 1 & 0xff;
    }
    if (*(byte *)(uVar5 + 0x10597a57/*ROM*/) == uVar2) {
      uVar8 = uVar5 + 2 & 0xff;
    }
    if (*(byte *)(uVar5 + 0x10597a58/*ROM*/) == uVar2) {
      uVar8 = uVar5 + 3 & 0xff;
    }
    if (*(byte *)(uVar5 + 0x10597a59/*ROM*/) == uVar2) {
      uVar8 = uVar5 + 4 & 0xff;
    }
    iVar6 = iVar6 + -1;
    uVar5 = uVar5 + 5;
  } while (-1 < iVar6);
  if (uVar2 == 0xc) {
    iVar6 = get_setting_by_index((int)param_1,0x3f);
    uStack_a = *(uint16_t *)(iVar6 * 2 + 0x10597aaa/*ROM*/);
    uVar3 = menu_item_register(*param_1,0x1910094);
    menu_list_build((int *)(uVar3),(uint16_t *)(&uStack_a),(uint8_t)(5),(uint8_t)(1));
    iVar6 = menu_item_register(*param_1,0x1910094);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    iVar6 = menu_item_register(*param_1,0x1910095);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
  }
  else if (uVar2 == 0xd) {
    iVar6 = get_setting_by_index((int)param_1,0x42);
    uStack_a = *(uint16_t *)(iVar6 * 2 + 0x10597aaa/*ROM*/);
    uVar3 = menu_item_register(*param_1,0x1910094);
    menu_list_build((int *)(uVar3),(uint16_t *)(&uStack_a),(uint8_t)(5),(uint8_t)(1));
    iVar6 = menu_item_register(*param_1,0x1910094);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    iVar6 = menu_item_register(*param_1,0x1910095);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
  }
  else if (uVar2 == 0xe) {
    iVar6 = get_setting_by_index((int)param_1,0x45);
    uStack_a = *(uint16_t *)(iVar6 * 2 + 0x10597aaa/*ROM*/);
    uVar3 = menu_item_register(*param_1,0x1910094);
    menu_list_build((int *)(uVar3),(uint16_t *)(&uStack_a),(uint8_t)(5),(uint8_t)(1));
    iVar6 = menu_item_register(*param_1,0x1910094);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
    iVar6 = menu_item_register(*param_1,0x1910095);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
  }
  else {
    iVar6 = menu_item_register(*param_1,auStack_c0[uVar8]);
    (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
  }
  uVar2 = get_setting_by_index((int)param_1,(uint)*(byte *)(uVar8 + 0x10597a8c/*ROM*/));
  uVar5 = get_setting_by_index((int)param_1,(uint)*(byte *)(uVar8 + 0x10597a9b/*ROM*/));
  uVar8 = 0xff;
  uVar4 = 0;
  iVar6 = 2;
  do {
    if (*(byte *)(uVar4 + 0x10597a64/*ROM*/) == uVar2) {
      uVar8 = uVar4 & 0xff;
    }
    if (*(byte *)(uVar4 + 0x10597a65/*ROM*/) == uVar2) {
      uVar8 = uVar4 + 1 & 0xff;
    }
    if (*(byte *)(uVar4 + 0x10597a66/*ROM*/) == uVar2) {
      uVar8 = uVar4 + 2 & 0xff;
    }
    if (*(byte *)(uVar4 + 0x10597a67/*ROM*/) == uVar2) {
      uVar8 = uVar4 + 3 & 0xff;
    }
    if (*(byte *)(uVar4 + 0x10597a68/*ROM*/) == uVar2) {
      uVar8 = uVar4 + 4 & 0xff;
    }
    iVar6 = iVar6 + -1;
    uVar4 = uVar4 + 5;
  } while (-1 < iVar6);
  iVar6 = menu_item_register(*param_1,auStack_c0[uVar8 + 0xf]);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
  uVar2 = 0xff;
  uVar8 = 0;
  iVar6 = 2;
  do {
    if (*(byte *)(uVar8 + 0x10597a64/*ROM*/) == uVar5) {
      uVar2 = uVar8 & 0xff;
    }
    if (*(byte *)(uVar8 + 0x10597a65/*ROM*/) == uVar5) {
      uVar2 = uVar8 + 1 & 0xff;
    }
    if (*(byte *)(uVar8 + 0x10597a66/*ROM*/) == uVar5) {
      uVar2 = uVar8 + 2 & 0xff;
    }
    if (*(byte *)(uVar8 + 0x10597a67/*ROM*/) == uVar5) {
      uVar2 = uVar8 + 3 & 0xff;
    }
    if (*(byte *)(uVar8 + 0x10597a68/*ROM*/) == uVar5) {
      uVar2 = uVar8 + 4 & 0xff;
    }
    iVar6 = iVar6 + -1;
    uVar8 = uVar8 + 5;
  } while (-1 < iVar6);
  iVar6 = menu_item_register(*param_1,auStack_c0[uVar2 + 0x1e]);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
  return;
}
