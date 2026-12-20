/* @k10d factory_test_host_delete @ 0x10470f92
 * name: verified (structural evidence: stores vtable 0x105a9ac8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a9ac8 (vtable 0x105a9ac8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a9ac8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void factory_test_host_delete(cls_105a9ac8 *param_1, uint param_2)

{
  if (param_1 != (cls_105a9ac8 *)0x0) {
    param_1->field_0x0 = 0x105a9ac8/*ROM*/;
    param_1->field_0x4 = 0x105a9b00/*ROM*/;
    param_1->field_0x18 = 0x105a9b18/*ROM*/;
    cls_105a2af8_delete(((char *)param_1 + 0x4c),2);
    cls_105a2c1c_delete(((char *)param_1 + 0x8),0);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
