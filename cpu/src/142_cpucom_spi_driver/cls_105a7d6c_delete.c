/* @k10d cls_105a7d6c_delete @ 0x104662f6
 * name: verified (structural evidence: stores vtable 0x105a7d6c to *this; heap_free(this) under (param_2 & 1))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7d6c (vtable 0x105a7d6c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7d6c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105a7d6c_delete(cls_105a7d6c *param_1, uint param_2)

{
  if (param_1 != (cls_105a7d6c *)0x0) {
    param_1->field_0x0 = 0x105a7d6c/*ROM*/;
    param_1->field_0x14 = 0x105a7d9c/*ROM*/;
    cls_105a2b30_delete(((char *)param_1 + 0x18),2);
    cls_105a2c1c_delete(((char *)param_1 + 0x4),0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
