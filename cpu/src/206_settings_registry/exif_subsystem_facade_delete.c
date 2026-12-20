/* @k10d cls_105b6980_delete @ 0x104a7cbc
 * name: verified (structural evidence: stores vtable 0x105b6980 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6980 (vtable 0x105b6980): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6980 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_subsystem_facade_delete(cls_105b6980 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6980 *)0x0) {
    *(void **)&param_1->field_0x0 = (void *)0x105b6980/*ROM*/;
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
