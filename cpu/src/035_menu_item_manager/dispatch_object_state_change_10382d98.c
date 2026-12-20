/* @k10d dispatch_object_state_change_10382d98 @ 0x10382d98
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on objects retrieved via menu_item_register based on param_2
 *   and param_3 values.
 * summary:
 *   The function calls menu_item_register twice with param_1 to obtain object pointers. It
 *   then performs virtual calls on these objects using the Cfront idiom. The specific
 *   virtual slot and arguments depend on the values of param_2 and param_3: if param_2 is
 *   0, it calls with argument 0 on both objects; if param_3 is 0, it calls with argument 1
 *   on the first object; otherwise, it calls with no additional argument on the second
 *   object. The role of menu_item_register and the specific objects are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_object_state_change_10382d98(int owner_id, int state_flag_a, int state_flag_b)

{
  int obj_a;
  int obj_b;
  int vtbl_a;
  int vtbl_b;
  int this_adj_a;
  int this_adj_b;

  obj_a = menu_item_register(owner_id,0x309000b);
  obj_b = menu_item_register(owner_id,0x309000f);

  if (state_flag_a == 0) {
    /* Cfront vtable dispatch: entry[1] (offset 8), 16-bit this-adjustment */
    vtbl_a = *(int *)(obj_a + 0xc);
    this_adj_a = *(short *)(vtbl_a + 8);
    ((vtbl_entry *)vtbl_a)[1].fn(this_adj_a + obj_a, 0);

    vtbl_b = *(int *)(obj_b + 0xc);
    this_adj_b = *(short *)(vtbl_b + 8);
    ((vtbl_entry *)vtbl_b)[1].fn(this_adj_b + obj_b, 0);
  }
  else if (state_flag_b == 0) {
    vtbl_a = *(int *)(obj_a + 0xc);
    this_adj_a = *(short *)(vtbl_a + 8);
    ((vtbl_entry *)vtbl_a)[1].fn(this_adj_a + obj_a, 1);
  }
  else {
    vtbl_b = *(int *)(obj_b + 0xc);
    this_adj_b = *(short *)(vtbl_b + 8);
    ((vtbl_entry *)vtbl_b)[1].fn(this_adj_b + obj_b);
  }
  return;
}
