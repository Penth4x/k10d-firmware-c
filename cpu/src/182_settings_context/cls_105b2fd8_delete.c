/* @k10d cls_105b2fd8_delete @ 0x10487222
 * name: verified (structural evidence: stores vtable 0x105b2fd8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 182_settings_context (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b2fd8 (vtable 0x105b2fd8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b2fd8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105b2fd8_delete(cls_105b2fd8 *param_1, uint param_2)

{
  if (param_1 != (cls_105b2fd8 *)0x0) {
    param_1->field_0x48 = (uintptr_t)(&DAT_105b2fd8/*ROM*/);
    param_1->field_0x5c = (uintptr_t)(&DAT_105b3010/*ROM*/);
    param_1->base_1059e478.field_0x0 = (uintptr_t)(&DAT_105b3028/*ROM*/);
    cls_105a2af8_delete(((char *)param_1 + 0x64),2);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    cls_105a2c1c_delete(((char *)param_1 + 0x4c),0);
    classic_menu_reg((uintptr_t)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
