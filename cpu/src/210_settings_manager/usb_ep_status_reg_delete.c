/* @k10d cls_105b719c_delete @ 0x104aad94
 * name: verified (structural evidence: stores vtable 0x105b719c to *this; heap_free(this) under (param_2 & 1))
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b719c (vtable 0x105b719c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b719c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void usb_ep_status_reg_delete(cls_105b719c *param_1,uint param_2)

{
  if (param_1 != (cls_105b719c *)0x0) {
    param_1->field_0x10 = 0x105b719c/*ROM*/;
    cls_105b7448_delete((cls_105b7448 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
