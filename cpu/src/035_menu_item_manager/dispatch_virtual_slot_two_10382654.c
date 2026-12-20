/* @k10d dispatch_virtual_slot_two_10382654 @ 0x10382654
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on a set of objects retrieved via menu_item_register, passing 0
 *   or 1 based on param_2.
 * summary:
 *   The function calls menu_item_register 18 times to obtain object pointers. It then
 *   branches on param_2: if 0, it calls virtual slot 2 on the first 15 objects (with
 *   specific 0/1 arguments), and if 1, it calls virtual slot 2 on all 18 objects with
 *   argument 0. The specific objects and the meaning of the virtual method are not
 *   identifiable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_virtual_slot_two_10382654(int register_key,int dispatch_mode)

{
  int item_01;
  int item_02;
  int item_03;
  int item_04;
  int item_05;
  int item_06;
  int item_07;
  int item_08;
  int item_09;
  int item_10;
  int item_11;
  int item_12;
  int item_13;
  int item_14;
  int item_15;
  int item_16;
  int item_17;
  int item_18;

  item_01 = menu_item_register(register_key,0x3090002);
  item_02 = menu_item_register(register_key,0x3090003);
  item_03 = menu_item_register(register_key,0x3090004);
  item_04 = menu_item_register(register_key,0x3090005);
  item_05 = menu_item_register(register_key,0x3090007);
  item_06 = menu_item_register(register_key,0x3090008);
  item_07 = menu_item_register(register_key,0x3090009);
  item_08 = menu_item_register(register_key,0x309000a);
  item_09 = menu_item_register(register_key,0x309000b);
  item_10 = menu_item_register(register_key,0x309000c);
  item_11 = menu_item_register(register_key,0x309000d);
  item_12 = menu_item_register(register_key,0x309000e);
  item_13 = menu_item_register(register_key,0x309000f);
  item_14 = menu_item_register(register_key,0x3090010);
  item_15 = menu_item_register(register_key,0x3090011);
  item_16 = menu_item_register(register_key,0x3090014);
  item_17 = menu_item_register(register_key,0x3090013);
  item_18 = menu_item_register(register_key,0x3090015);

  if (dispatch_mode == 0) {
    /* vtable slot 2: this = obj + *(int16*)(vtable_base + 8), arg = 1 */
    (((vtbl_entry *)(*(int *)(item_01 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_01 + 0xc) + 8) + item_01, 1);
    (((vtbl_entry *)(*(int *)(item_02 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_02 + 0xc) + 8) + item_02, 1);
    (((vtbl_entry *)(*(int *)(item_03 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_03 + 0xc) + 8) + item_03, 1);
    (((vtbl_entry *)(*(int *)(item_04 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_04 + 0xc) + 8) + item_04, 1);
    (((vtbl_entry *)(*(int *)(item_05 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_05 + 0xc) + 8) + item_05, 1);
    (((vtbl_entry *)(*(int *)(item_06 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_06 + 0xc) + 8) + item_06, 0);
    (((vtbl_entry *)(*(int *)(item_07 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_07 + 0xc) + 8) + item_07, 0);
    (((vtbl_entry *)(*(int *)(item_08 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_08 + 0xc) + 8) + item_08, 0);
    (((vtbl_entry *)(*(int *)(item_09 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_09 + 0xc) + 8) + item_09, 0);
    (((vtbl_entry *)(*(int *)(item_10 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_10 + 0xc) + 8) + item_10, 0);
    (((vtbl_entry *)(*(int *)(item_11 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_11 + 0xc) + 8) + item_11, 0);
    (((vtbl_entry *)(*(int *)(item_12 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_12 + 0xc) + 8) + item_12, 0);
    (((vtbl_entry *)(*(int *)(item_13 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_13 + 0xc) + 8) + item_13, 0);
    (((vtbl_entry *)(*(int *)(item_14 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_14 + 0xc) + 8) + item_14, 1);
    (((vtbl_entry *)(*(int *)(item_15 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_15 + 0xc) + 8) + item_15, 1);
  }
  else if (dispatch_mode == 1) {
    /* vtable slot 2 on all 18 items, arg = 0 */
    (((vtbl_entry *)(*(int *)(item_01 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_01 + 0xc) + 8) + item_01, 0);
    (((vtbl_entry *)(*(int *)(item_02 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_02 + 0xc) + 8) + item_02, 0);
    (((vtbl_entry *)(*(int *)(item_03 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_03 + 0xc) + 8) + item_03, 0);
    (((vtbl_entry *)(*(int *)(item_04 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_04 + 0xc) + 8) + item_04, 0);
    (((vtbl_entry *)(*(int *)(item_05 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_05 + 0xc) + 8) + item_05, 0);
    (((vtbl_entry *)(*(int *)(item_06 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_06 + 0xc) + 8) + item_06, 0);
    (((vtbl_entry *)(*(int *)(item_07 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_07 + 0xc) + 8) + item_07, 0);
    (((vtbl_entry *)(*(int *)(item_08 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_08 + 0xc) + 8) + item_08, 0);
    (((vtbl_entry *)(*(int *)(item_09 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_09 + 0xc) + 8) + item_09, 0);
    (((vtbl_entry *)(*(int *)(item_10 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_10 + 0xc) + 8) + item_10, 0);
    (((vtbl_entry *)(*(int *)(item_11 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_11 + 0xc) + 8) + item_11, 0);
    (((vtbl_entry *)(*(int *)(item_12 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_12 + 0xc) + 8) + item_12, 0);
    (((vtbl_entry *)(*(int *)(item_13 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_13 + 0xc) + 8) + item_13, 0);
    (((vtbl_entry *)(*(int *)(item_14 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_14 + 0xc) + 8) + item_14, 0);
    (((vtbl_entry *)(*(int *)(item_15 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_15 + 0xc) + 8) + item_15, 0);
    (((vtbl_entry *)(*(int *)(item_16 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_16 + 0xc) + 8) + item_16, 0);
    (((vtbl_entry *)(*(int *)(item_17 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_17 + 0xc) + 8) + item_17, 0);
    (((vtbl_entry *)(*(int *)(item_18 + 0xc)))[1].fn)(
        *(short *)(*(int *)(item_18 + 0xc) + 8) + item_18, 0);
  }
  return;
}
