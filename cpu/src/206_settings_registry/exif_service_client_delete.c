/* @k10d cls_105b6938_delete @ 0x104a7800
 * name: verified (structural evidence: stores vtable 0x105b6938 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6938 (vtable 0x105b6938): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6938 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_service_client_delete(cls_105b6938 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6938 *)0x0) {
    param_1->field_0x0 = (uint)0x105b6938/*ROM*/;
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
