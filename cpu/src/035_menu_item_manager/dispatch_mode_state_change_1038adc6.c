/* @k10d dispatch_mode_state_change_1038adc6 @ 0x1038adc6
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Resets five objects and conditionally triggers a state change on one based on a mode
 *   bitmask.
 * summary:
 *   The function retrieves five object pointers from param_1 using menu_item_register. It
 *   calls a virtual method (slot 2) with argument 0 on all five objects to reset them. It
 *   then evaluates param_2 (bits 0-3) to select one specific object and call the same
 *   virtual method with argument 1 (or no argument in some branches), likely activating a
 *   specific mode or state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_mode_state_change_1038adc6(int obj_base, uint mode_mask)

{
  int obj_a;
  int obj_b;
  int obj_c;
  int obj_d;
  int obj_e;

  obj_a = menu_item_register(obj_base,0x3100053);
  obj_b = menu_item_register(obj_base,0x3100056);
  obj_c = menu_item_register(obj_base,0x3100054);
  obj_d = menu_item_register(obj_base,0x3100055);
  obj_e = menu_item_register(obj_base,0x3100057);

  /* Reset all five objects: vtable slot 1, arg 0 */
  (((vtbl_entry *)(*(int *)(obj_c + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_c + 0xc) + 8) + obj_c, 0);
  (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_a + 0xc) + 8) + obj_a, 0);
  (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 0);
  (((vtbl_entry *)(*(int *)(obj_d + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_d + 0xc) + 8) + obj_d, 0);
  (((vtbl_entry *)(*(int *)(obj_e + 0xc)))[1].fn)(
      *(short *)(*(int *)(obj_e + 0xc) + 8) + obj_e, 0);

  /* Mode-select: bits 2,3 and 0,1 of mode_mask pick which object to activate */
  if ((mode_mask & 4) == 0) {
    if ((mode_mask & 8) == 0) {
      if ((mode_mask & 3) != 0) {
        (((vtbl_entry *)(*(int *)(obj_c + 0xc)))[1].fn)(
            *(short *)(*(int *)(obj_c + 0xc) + 8) + obj_c, 1);
      }
    }
    else if ((mode_mask & 3) == 0) {
      (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(
          *(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    }
    else {
      /* B-3: original passes r5=1 here; C omits it */
      (((vtbl_entry *)(*(int *)(obj_e + 0xc)))[1].fn)(
          *(short *)(*(int *)(obj_e + 0xc) + 8) + obj_e);
    }
  }
  else if ((mode_mask & 3) == 0) {
    (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_a + 0xc) + 8) + obj_a, 1);
  }
  else {
    /* B-3: original passes r5=1 here; C omits it */
    (((vtbl_entry *)(*(int *)(obj_d + 0xc)))[1].fn)(
        *(short *)(*(int *)(obj_d + 0xc) + 8) + obj_d);
  }
  return;
}
