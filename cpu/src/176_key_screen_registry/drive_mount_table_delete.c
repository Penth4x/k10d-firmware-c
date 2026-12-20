/* @k10d drive_mount_table_delete @ 0x10481ed6
 * name: verified (structural evidence: stores vtable 0x105ab5a8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab5a8 (vtable 0x105ab5a8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab5a8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void drive_mount_table_delete(cls_105ab5a8 *param_1, uint param_2)

{
  if (param_1 != (cls_105ab5a8 *)0x0) {
    param_1->field_0x0 = 0x105ab5a8/*ROM*/;
    param_1->field_0x4 = 0x105ab5d8/*ROM*/;
    cls_1059e408_delete((cls_1059e408 *)(void *)((char *)param_1 + 0x4),0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
