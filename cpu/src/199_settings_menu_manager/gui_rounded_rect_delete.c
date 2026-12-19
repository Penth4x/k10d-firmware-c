/* @k10d gui_rounded_rect_delete @ 0x10495634
 * name: verified (structural evidence: stores vtable 0x105b4ef0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b4ef0 (vtable 0x105b4ef0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b4ef0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_rounded_rect_delete(cls_105b4ef0 *param_1,uint param_2)

{
  if (param_1 != (cls_105b4ef0 *)0x0) {
    param_1->field_0xc = (uint32_t)&DAT_105b4ef0/*ROM*/;
    gui_rect_delete((cls_105b4bbc *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
