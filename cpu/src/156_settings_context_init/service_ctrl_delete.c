/* @k10d service_ctrl_delete @ 0x1046d4f2
 * name: verified (structural evidence: stores vtable 0x105a9068 to *this; heap_free(this) under (param_2 & 1))
 * unit: 156_settings_context_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a9068 (vtable 0x105a9068): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a9068 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void service_ctrl_delete(cls_105a9068 *param_1, uint param_2)

{
  if (param_1 != (cls_105a9068 *)0x0) {
    param_1->field_0x0 = 0x105a9068/*ROM*/;
    param_1->field_0x4 = 0x105a90a0/*ROM*/;
    param_1->field_0x8 = 0x105a90b8/*ROM*/;
    cls_105a2af8_delete(((char *)param_1 + 0x44),2);
    cls_1059e408_delete((cls_1059e408 *)(void *)((char *)param_1 + 0x8),0);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
