/* @k10d lens_com_check_screen_delete @ 0x10486f98
 * name: verified (ROM-verified: Lens Communication Check Screen destructor, vtable 0x105b2f68)
 * unit: 181_test_mode_init
 * purpose:
 *   Deleting destructor of class cls_105b2f68 (Lens Communication Check Screen).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void lens_com_check_screen_delete(cls_105b2f68 *param_1,uint param_2)

{
  if (param_1 != (cls_105b2f68 *)0x0) {
    param_1->field_0x48 = (uint)(uint32_t *)&DAT_105b2f68/*ROM*/;
    param_1->field_0x5c = (uint)(uint32_t *)&DAT_105b2f98/*ROM*/;
    cls_105a2af8_delete(&param_1->field_0x60,2);
    cls_105a2c1c_delete(&param_1->field_0x4c,0);
    classic_menu_reg((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
