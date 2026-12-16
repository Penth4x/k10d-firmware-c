/* @k10d cls_105ab560_delete @ 0x10481b36
 * name: verified (structural evidence: stores vtable 0x105ab560 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab560 (vtable 0x105ab560): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab560 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105ab560_delete(cls_105ab560 *param_1, uint param_2)

{
  if (param_1 != (cls_105ab560 *)0x0) {
    param_1->field_0x0 = 0x105ab560/*ROM*/;
    param_1->field_0x4 = 0x105ab590/*ROM*/;
    free_heap_if_flagged_10482f3c(((char *)param_1 + 0x1c),2);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
