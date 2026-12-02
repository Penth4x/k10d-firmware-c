/* @k10d cls_105d77cc_delete @ 0x105214a6
 * name: verified (structural evidence: stores vtable 0x105d77cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d77cc (vtable 0x105d77cc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d77cc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105d77cc_delete(cls_105d77cc *param_1,uint param_2)

{
  if (param_1 != (cls_105d77cc *)0x0) {
    param_1->field_0xc = 0x105d77cc/*ROM*/;
    cls_105d7f58_delete((cls_105d7f58 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
