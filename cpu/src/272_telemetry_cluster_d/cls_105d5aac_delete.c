/* @k10d cls_105d5aac_delete @ 0x10513068
 * name: verified (structural evidence: stores vtable 0x105d5aac to *this; heap_free(this) under (param_2 & 1))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5aac (vtable 0x105d5aac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5aac to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"

void cls_105d5aac_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x105d5aac/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105d5c1c/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
