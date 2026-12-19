/* @k10d si_all_on_screen_delete @ 0x1048a7a2
 * name: verified (ROM-verified: SI_ALL_ON Superimpose Screen destructor, vtable 0x105b3a84)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Deleting destructor of class cls_105b3a84 (SI_ALL_ON Superimpose Screen).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void si_all_on_screen_delete(cls_105b3a84 *param_1,uint param_2)

{
  if (param_1 != (cls_105b3a84 *)0x0) {
    param_1->field_0x48 = (uint)(uint32_t *)&DAT_105b3a84/*ROM*/;
    param_1->field_0x5c = (uint)(uint32_t *)&DAT_105b3ab4/*ROM*/;
    cls_105a2af8_delete(&param_1->field_0x60, 2);
    cls_105a2c1c_delete(&param_1->field_0x4c, 0);
    classic_menu_reg((int)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
}
