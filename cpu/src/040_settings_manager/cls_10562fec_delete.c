/* @k10d cls_10562fec_delete @ 0x10396d90
 * name: verified (structural evidence: stores vtable 0x10562fec to *this; heap_free(this) under (param_2 & 1))
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10562fec (vtable 0x10562fec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10562fec to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_10562fec_delete(cls_10562fec *param_1,uint param_2)

{
  if (param_1 != (cls_10562fec *)0x0) {
    param_1->field_0x0 = (uint32_t)&DAT_10562fec/*ROM*/;
    cls_10563c60_delete((cls_10563c60 *)&param_1->field_0x8,2);
    cls_10562b98_delete((cls_10562b98 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
