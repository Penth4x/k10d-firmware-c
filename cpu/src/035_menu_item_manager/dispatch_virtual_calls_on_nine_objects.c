/* @k10d dispatch_virtual_calls_on_nine_objects @ 0x1037f7f2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves nine object pointers and invokes a virtual method on each, passing 0, then
 *   conditionally passes 1 to a subset based on param_2.
 * summary:
 *   The function calls menu_item_register nine times with param_1 to obtain object
 *   pointers. It then performs a virtual call (slot 2) on each object with argument 0.
 *   Depending on param_2, it performs a second virtual call with argument 1 on either the
 *   first, second, third, fourth, sixth, and seventh objects (if param_2 is 0) or the
 *   fifth, eighth, and ninth objects (if param_2 is 1). The specific camera subsystem is
 *   not identifiable from the provided pseudocode and callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_virtual_calls_on_nine_objects(int menu_id,int dispatch_mode)

{
  int obj_a;
  int obj_b;
  int obj_c;
  int obj_d;
  int obj_e;
  int obj_f;
  int obj_g;
  int obj_h;
  int obj_i;

  obj_a = menu_item_register(menu_id,0x3070001);
  obj_b = menu_item_register(menu_id,0x3070003);
  obj_c = menu_item_register(menu_id,0x3070004);
  obj_d = menu_item_register(menu_id,0x3070005);
  obj_e = menu_item_register(menu_id,0x3070007);
  obj_f = menu_item_register(menu_id,0x3070017);
  obj_g = menu_item_register(menu_id,0x3070018);
  obj_h = menu_item_register(menu_id,0x3070019);
  obj_i = menu_item_register(menu_id,0x307001a);

  /* Virtual dispatch: vtable slot 1 (offset 8), 16-bit this-adjustment */
  (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_a + 0xc) + 8) + obj_a, 0);
  (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 0);
  (((vtbl_entry *)(*(int *)(obj_c + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_c + 0xc) + 8) + obj_c, 0);
  (((vtbl_entry *)(*(int *)(obj_d + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_d + 0xc) + 8) + obj_d, 0);
  (((vtbl_entry *)(*(int *)(obj_e + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_e + 0xc) + 8) + obj_e, 0);
  (((vtbl_entry *)(*(int *)(obj_f + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_f + 0xc) + 8) + obj_f, 0);
  (((vtbl_entry *)(*(int *)(obj_g + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_g + 0xc) + 8) + obj_g, 0);
  (((vtbl_entry *)(*(int *)(obj_h + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_h + 0xc) + 8) + obj_h, 0);
  (((vtbl_entry *)(*(int *)(obj_i + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_i + 0xc) + 8) + obj_i, 0);

  if (dispatch_mode == 0) {
    (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_a + 0xc) + 8) + obj_a, 1);
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    (((vtbl_entry *)(*(int *)(obj_c + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_c + 0xc) + 8) + obj_c, 1);
    (((vtbl_entry *)(*(int *)(obj_d + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_d + 0xc) + 8) + obj_d, 1);
    (((vtbl_entry *)(*(int *)(obj_f + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_f + 0xc) + 8) + obj_f, 1);
    (((vtbl_entry *)(*(int *)(obj_g + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_g + 0xc) + 8) + obj_g, 1);
  }
  else if (dispatch_mode == 1) {
    (((vtbl_entry *)(*(int *)(obj_e + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_e + 0xc) + 8) + obj_e, 1);
    (((vtbl_entry *)(*(int *)(obj_h + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_h + 0xc) + 8) + obj_h, 1);
    (((vtbl_entry *)(*(int *)(obj_i + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_i + 0xc) + 8) + obj_i, 1);
  }
  return;
}
