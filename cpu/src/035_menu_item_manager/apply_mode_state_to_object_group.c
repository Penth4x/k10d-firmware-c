/* @k10d apply_mode_state_to_object_group @ 0x1038d7d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on a subset of 22 objects retrieved from a container, passing
 *   a mode-dependent boolean flag.
 * summary:
 *   The function calls menu_item_register 22 times with param_1 to retrieve object
 *   pointers. It then branches on param_2 (0-3) to call virtual slot 2 on specific objects,
 *   passing either 1 or 0 as the second argument. The specific objects and flags selected
 *   vary by mode, but the semantic meaning of the virtual call is not determinable from the
 *   pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void apply_mode_state_to_object_group(int group_id, int mode)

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
  int item_0a;
  int item_0b;
  int item_0c;
  int item_0d;
  int item_0e;
  int item_0f;
  int item_10;
  int item_11;
  int item_12;
  int item_13;
  int item_14;
  int item_15;

  item_01 = menu_item_register(group_id,0x3130001);
  item_02 = menu_item_register(group_id,0x3130002);
  item_03 = menu_item_register(group_id,0x3130003);
  item_04 = menu_item_register(group_id,0x3130004);
  item_05 = menu_item_register(group_id,0x3130005);
  item_06 = menu_item_register(group_id,0x3130006);
  item_07 = menu_item_register(group_id,0x3130007);
  item_08 = menu_item_register(group_id,0x3130008);
  item_09 = menu_item_register(group_id,0x3130009);
  item_0a = menu_item_register(group_id,0x313000a);
  item_0b = menu_item_register(group_id,0x313000b);
  item_0c = menu_item_register(group_id,0x313000c);
  item_0d = menu_item_register(group_id,0x313000d);
  item_0e = menu_item_register(group_id,0x313000e);
  item_0f = menu_item_register(group_id,0x313000f);
  item_10 = menu_item_register(group_id,0x3130010);
  item_11 = menu_item_register(group_id,0x3130011);
  item_12 = menu_item_register(group_id,0x3130012);
  item_13 = menu_item_register(group_id,0x3130013);
  item_14 = menu_item_register(group_id,0x3130014);
  item_15 = menu_item_register(group_id,0x3130015);
  menu_item_register(group_id,0x3130016);

  if (mode == 0) {
    (((vtbl_entry *)(*(int *)(item_01 + 0xc)))[1].fn)(*(short *)(*(int *)(item_01 + 0xc) + 8) + item_01, 1);
    (((vtbl_entry *)(*(int *)(item_07 + 0xc)))[1].fn)(*(short *)(*(int *)(item_07 + 0xc) + 8) + item_07, 1);
    (((vtbl_entry *)(*(int *)(item_08 + 0xc)))[1].fn)(*(short *)(*(int *)(item_08 + 0xc) + 8) + item_08, 1);
    (((vtbl_entry *)(*(int *)(item_09 + 0xc)))[1].fn)(*(short *)(*(int *)(item_09 + 0xc) + 8) + item_09, 1);
    (((vtbl_entry *)(*(int *)(item_0d + 0xc)))[1].fn)(*(short *)(*(int *)(item_0d + 0xc) + 8) + item_0d, 0);
    (((vtbl_entry *)(*(int *)(item_0f + 0xc)))[1].fn)(*(short *)(*(int *)(item_0f + 0xc) + 8) + item_0f, 1);
    (((vtbl_entry *)(*(int *)(item_10 + 0xc)))[1].fn)(*(short *)(*(int *)(item_10 + 0xc) + 8) + item_10, 0);
    (((vtbl_entry *)(*(int *)(item_13 + 0xc)))[1].fn)(*(short *)(*(int *)(item_13 + 0xc) + 8) + item_13, 0);
    (((vtbl_entry *)(*(int *)(item_14 + 0xc)))[1].fn)(*(short *)(*(int *)(item_14 + 0xc) + 8) + item_14, 0);
    (((vtbl_entry *)(*(int *)(item_15 + 0xc)))[1].fn)(*(short *)(*(int *)(item_15 + 0xc) + 8) + item_15, 0);
  }
  else if (mode == 1) {
    (((vtbl_entry *)(*(int *)(item_01 + 0xc)))[1].fn)(*(short *)(*(int *)(item_01 + 0xc) + 8) + item_01, 1);
    (((vtbl_entry *)(*(int *)(item_07 + 0xc)))[1].fn)(*(short *)(*(int *)(item_07 + 0xc) + 8) + item_07, 1);
    (((vtbl_entry *)(*(int *)(item_08 + 0xc)))[1].fn)(*(short *)(*(int *)(item_08 + 0xc) + 8) + item_08, 1);
    (((vtbl_entry *)(*(int *)(item_09 + 0xc)))[1].fn)(*(short *)(*(int *)(item_09 + 0xc) + 8) + item_09, 1);
    (((vtbl_entry *)(*(int *)(item_0d + 0xc)))[1].fn)(*(short *)(*(int *)(item_0d + 0xc) + 8) + item_0d, 0);
    (((vtbl_entry *)(*(int *)(item_0f + 0xc)))[1].fn)(*(short *)(*(int *)(item_0f + 0xc) + 8) + item_0f, 0);
    (((vtbl_entry *)(*(int *)(item_10 + 0xc)))[1].fn)(*(short *)(*(int *)(item_10 + 0xc) + 8) + item_10, 1);
    (((vtbl_entry *)(*(int *)(item_13 + 0xc)))[1].fn)(*(short *)(*(int *)(item_13 + 0xc) + 8) + item_13, 0);
    (((vtbl_entry *)(*(int *)(item_14 + 0xc)))[1].fn)(*(short *)(*(int *)(item_14 + 0xc) + 8) + item_14, 0);
    (((vtbl_entry *)(*(int *)(item_15 + 0xc)))[1].fn)(*(short *)(*(int *)(item_15 + 0xc) + 8) + item_15, 0);
  }
  else if (mode == 2) {
    (((vtbl_entry *)(*(int *)(item_01 + 0xc)))[1].fn)(*(short *)(*(int *)(item_01 + 0xc) + 8) + item_01, 1);
    (((vtbl_entry *)(*(int *)(item_07 + 0xc)))[1].fn)(*(short *)(*(int *)(item_07 + 0xc) + 8) + item_07, 1);
    (((vtbl_entry *)(*(int *)(item_08 + 0xc)))[1].fn)(*(short *)(*(int *)(item_08 + 0xc) + 8) + item_08, 1);
    (((vtbl_entry *)(*(int *)(item_09 + 0xc)))[1].fn)(*(short *)(*(int *)(item_09 + 0xc) + 8) + item_09, 1);
    (((vtbl_entry *)(*(int *)(item_0a + 0xc)))[1].fn)(*(short *)(*(int *)(item_0a + 0xc) + 8) + item_0a, 0);
    (((vtbl_entry *)(*(int *)(item_0b + 0xc)))[1].fn)(*(short *)(*(int *)(item_0b + 0xc) + 8) + item_0b, 0);
    (((vtbl_entry *)(*(int *)(item_0c + 0xc)))[1].fn)(*(short *)(*(int *)(item_0c + 0xc) + 8) + item_0c, 0);
    (((vtbl_entry *)(*(int *)(item_0d + 0xc)))[1].fn)(*(short *)(*(int *)(item_0d + 0xc) + 8) + item_0d, 0);
    (((vtbl_entry *)(*(int *)(item_0f + 0xc)))[1].fn)(*(short *)(*(int *)(item_0f + 0xc) + 8) + item_0f, 0);
    (((vtbl_entry *)(*(int *)(item_10 + 0xc)))[1].fn)(*(short *)(*(int *)(item_10 + 0xc) + 8) + item_10, 0);
    (((vtbl_entry *)(*(int *)(item_11 + 0xc)))[1].fn)(*(short *)(*(int *)(item_11 + 0xc) + 8) + item_11, 0);
    (((vtbl_entry *)(*(int *)(item_12 + 0xc)))[1].fn)(*(short *)(*(int *)(item_12 + 0xc) + 8) + item_12, 0);
  }
  else if (mode == 3) {
    (((vtbl_entry *)(*(int *)(item_01 + 0xc)))[1].fn)(*(short *)(*(int *)(item_01 + 0xc) + 8) + item_01, 1);
    (((vtbl_entry *)(*(int *)(item_02 + 0xc)))[1].fn)(*(short *)(*(int *)(item_02 + 0xc) + 8) + item_02, 0);
    (((vtbl_entry *)(*(int *)(item_03 + 0xc)))[1].fn)(*(short *)(*(int *)(item_03 + 0xc) + 8) + item_03, 0);
    (((vtbl_entry *)(*(int *)(item_04 + 0xc)))[1].fn)(*(short *)(*(int *)(item_04 + 0xc) + 8) + item_04, 0);
    (((vtbl_entry *)(*(int *)(item_05 + 0xc)))[1].fn)(*(short *)(*(int *)(item_05 + 0xc) + 8) + item_05, 0);
    (((vtbl_entry *)(*(int *)(item_06 + 0xc)))[1].fn)(*(short *)(*(int *)(item_06 + 0xc) + 8) + item_06, 0);
    (((vtbl_entry *)(*(int *)(item_07 + 0xc)))[1].fn)(*(short *)(*(int *)(item_07 + 0xc) + 8) + item_07, 0);
    (((vtbl_entry *)(*(int *)(item_08 + 0xc)))[1].fn)(*(short *)(*(int *)(item_08 + 0xc) + 8) + item_08, 0);
    (((vtbl_entry *)(*(int *)(item_09 + 0xc)))[1].fn)(*(short *)(*(int *)(item_09 + 0xc) + 8) + item_09, 0);
    (((vtbl_entry *)(*(int *)(item_0a + 0xc)))[1].fn)(*(short *)(*(int *)(item_0a + 0xc) + 8) + item_0a, 0);
    (((vtbl_entry *)(*(int *)(item_0b + 0xc)))[1].fn)(*(short *)(*(int *)(item_0b + 0xc) + 8) + item_0b, 0);
    (((vtbl_entry *)(*(int *)(item_0c + 0xc)))[1].fn)(*(short *)(*(int *)(item_0c + 0xc) + 8) + item_0c, 0);
    (((vtbl_entry *)(*(int *)(item_0d + 0xc)))[1].fn)(*(short *)(*(int *)(item_0d + 0xc) + 8) + item_0d, 0);
    (((vtbl_entry *)(*(int *)(item_0e + 0xc)))[1].fn)(*(short *)(*(int *)(item_0e + 0xc) + 8) + item_0e, 0);
    (((vtbl_entry *)(*(int *)(item_0f + 0xc)))[1].fn)(*(short *)(*(int *)(item_0f + 0xc) + 8) + item_0f, 0);
    (((vtbl_entry *)(*(int *)(item_10 + 0xc)))[1].fn)(*(short *)(*(int *)(item_10 + 0xc) + 8) + item_10, 0);
    (((vtbl_entry *)(*(int *)(item_11 + 0xc)))[1].fn)(*(short *)(*(int *)(item_11 + 0xc) + 8) + item_11, 0);
    (((vtbl_entry *)(*(int *)(item_12 + 0xc)))[1].fn)(*(short *)(*(int *)(item_12 + 0xc) + 8) + item_12, 0);
    (((vtbl_entry *)(*(int *)(item_13 + 0xc)))[1].fn)(*(short *)(*(int *)(item_13 + 0xc) + 8) + item_13, 0);
    (((vtbl_entry *)(*(int *)(item_14 + 0xc)))[1].fn)(*(short *)(*(int *)(item_14 + 0xc) + 8) + item_14, 0);
    (((vtbl_entry *)(*(int *)(item_15 + 0xc)))[1].fn)(*(short *)(*(int *)(item_15 + 0xc) + 8) + item_15, 0);
  }
  return;
}
