/* @k10d cls_105aa498_delete @ 0x104762b2
 * name: verified (structural evidence: stores vtable 0x105aa498 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa498 (vtable 0x105aa498): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa498 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105aa498_delete(cls_105aa498 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa498 *)0x0) {
    param_1->field_0x0 = 0x105aa498/*ROM*/;
    free_heap_if_flag_set_1045c56c((char *)((int)((char *)param_1 + 0x58)),2);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
