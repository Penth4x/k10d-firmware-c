/* @k10d body_eeprom_editor_delete @ 0x10489d50
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor controller destructor, vtable 0x105b3998)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Deleting destructor of class cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void body_eeprom_editor_delete(cls_105b3998 *param_1,uint param_2)

{
  if (param_1 != (cls_105b3998 *)0x0) {
    param_1->field_0x48 = (uint32_t)0x105b3998/*ROM*/;
    classic_menu_reg((int)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
}
