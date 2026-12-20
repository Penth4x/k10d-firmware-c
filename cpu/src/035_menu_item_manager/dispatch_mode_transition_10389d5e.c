/* @k10d dispatch_mode_transition_10389d5e @ 0x10389d5e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Calls a mode-specific handler and invokes a virtual method on objects retrieved from
 *   param_1.
 * summary:
 *   Retrieves seven object pointers from param_1 using menu_item_register. If param_2 is 1,
 *   calls register_and_select_menu_items_10389e9a and invokes a virtual method on the first
 *   object. Otherwise, calls invoke_virtual_slot_two_1038a0ae and invokes the same virtual
 *   method on all seven objects. The virtual call uses the Cfront idiom to call slot 2 of
 *   the object's vtable.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_mode_transition_10389d5e(int mode_id,int select_flag,uint32_t arg_a,uint32_t arg_b,uint32_t arg_c)

{
  int item_1;
  int item_2;
  int item_3;
  int item_4;
  int item_5;
  int item_6;
  int item_7;

  item_1 = menu_item_register(mode_id,0x3100023);
  item_2 = menu_item_register(mode_id,0x310001d);
  item_3 = menu_item_register(mode_id,0x310001e);
  item_4 = menu_item_register(mode_id,0x310001f);
  item_5 = menu_item_register(mode_id,0x3100020);
  item_6 = menu_item_register(mode_id,0x3100021);
  item_7 = menu_item_register(mode_id,0x3100022);
  if (select_flag == 1) {
    register_and_select_menu_items_10389e9a(mode_id,arg_a,arg_b,arg_c);
    /* Cfront vtable slot-2 dispatch: this-adjustment is a signed 16-bit offset at vtbl+0x14 */
    (((vtbl_entry*)(*(int *)(item_1 + 0xc)))[1].fn)(*(short *)(*(int *)(item_1 + 0xc) + 8) + item_1,0);
  }
  else {
    invoke_virtual_slot_two_1038a0ae(mode_id,select_flag);
    (((vtbl_entry*)(*(int *)(item_2 + 0xc)))[1].fn)(*(short *)(*(int *)(item_2 + 0xc) + 8) + item_2,0);
    (((vtbl_entry*)(*(int *)(item_3 + 0xc)))[1].fn)(*(short *)(*(int *)(item_3 + 0xc) + 8) + item_3,0);
    (((vtbl_entry*)(*(int *)(item_4 + 0xc)))[1].fn)(*(short *)(*(int *)(item_4 + 0xc) + 8) + item_4,0);
    (((vtbl_entry*)(*(int *)(item_5 + 0xc)))[1].fn)(*(short *)(*(int *)(item_5 + 0xc) + 8) + item_5,0);
    (((vtbl_entry*)(*(int *)(item_6 + 0xc)))[1].fn)(*(short *)(*(int *)(item_6 + 0xc) + 8) + item_6,0);
    (((vtbl_entry*)(*(int *)(item_7 + 0xc)))[1].fn)(*(short *)(*(int *)(item_7 + 0xc) + 8) + item_7,0);
  }
  return;
}
