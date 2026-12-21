/* @k10d cls_105b8a04_delete @ 0x104b7698
 * name: verified (structural evidence: stores vtable 0x105b8a04 to *this; heap_free(this) under (param_2 & 1))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b8a04 (vtable 0x105b8a04): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b8a04 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_snapshot.h"

void script_shutter_ctrl_delete(cls_105b8a04 *param_1,uint param_2)

{
  if (param_1 != (cls_105b8a04 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b8a04/*ROM*/);
    settings_snap_delete((SettingsSnapshot *)(uintptr_t)(&param_1->field_0x10), 2);
    cls_105a2af8_delete(&param_1->field_0x4,2);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
