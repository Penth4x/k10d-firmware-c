/* @k10d gui_numeric_label_delete @ 0x1048f028
 * name: verified (structural evidence: stores vtable 0x105b3f00 to *this; heap_free(this) under (param_2 & 1))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3f00 (vtable 0x105b3f00): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3f00 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_drawable.h"

void gui_numeric_label_delete(cls_105b3f00 *param_1,uint param_2)

{
  if (param_1 != (cls_105b3f00 *)0x0) {
    *(uint32_t *)&param_1->field_0x20 = (uint32_t)&DAT_105b3f00/*ROM*/;
    gui_drawable_delete((GuiDrawable *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
