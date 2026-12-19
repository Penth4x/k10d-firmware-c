/* @k10d lens_rom_editor_delete @ 0x1051f682
 * name: verified (ROM-verified: Lens ROM Editor destructor, vtable 0x105d6fa0)
 * unit: 278_sr_calibration_ui
 * purpose:
 *   Deleting destructor of class cls_105d6fa0 (Lens ROM Editor).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void lens_rom_editor_delete(cls_105d6fa0 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6fa0 *)0x0) {
    param_1->field_0x48 = (uint32_t)0x105d6fa0/*ROM*/;
    classic_menu_reg((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
