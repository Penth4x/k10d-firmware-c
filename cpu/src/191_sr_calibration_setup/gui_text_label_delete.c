/* @k10d gui_text_label_delete @ 0x1048ed8e
 * name: verified (structural evidence: stores vtable 0x105b3ee0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3ee0 (vtable 0x105b3ee0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3ee0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_drawable.h"

void gui_text_label_delete(cls_105b3ee0 *param_1,uint param_2)

{
  if (param_1 != (cls_105b3ee0 *)0x0) {
    param_1->field_0x20 = (uint)(uintptr_t)&DAT_105b3ee0/*ROM*/;
    gui_drawable_delete((GuiDrawable *)(uintptr_t)((int)(uintptr_t)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
