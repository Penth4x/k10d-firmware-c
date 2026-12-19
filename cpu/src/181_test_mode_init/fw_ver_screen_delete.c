/* @k10d fw_ver_screen_delete @ 0x10486d68
 * name: verified (ROM-verified: Firmware Version Splash Screen destructor, vtable 0x105b2f20)
 * unit: 181_test_mode_init
 * purpose:
 *   Deleting destructor of class cls_105b2f20 (Firmware Version Splash Screen).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fw_ver_screen_delete(cls_105b2f20 *param_1,uint param_2)

{
  if (param_1 != (cls_105b2f20 *)0x0) {
    param_1->field_0x48 = (uint)(uint32_t *)&DAT_105b2f20/*ROM*/;
    param_1->field_0x50 = (uint)(uint32_t *)&DAT_105b2f50/*ROM*/;
    cls_105a2a8c_delete(&param_1->field_0x4c,0);
    classic_menu_reg((uint)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
