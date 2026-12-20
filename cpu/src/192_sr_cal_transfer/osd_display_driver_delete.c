/* @k10d osd_display_driver_delete @ 0x1048f2f6
 * name: verified (structural evidence: stores vtable 0x105b3fbc to *this; heap_free(this) under (param_2 & 1))
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3fbc (vtable 0x105b3fbc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3fbc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void osd_display_driver_delete(cls_105b3fbc *param_1,uint param_2)

{
  if (param_1 != (cls_105b3fbc *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b3fbc/*ROM*/);
    param_1->field_0x4 = 0x105b3fec/*ROM*/;
    cls_105a2af8_delete(&param_1->field_0x24,2);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
