/* @k10d cls_105a023c_delete @ 0x10439772
 * name: verified (structural evidence: stores vtable 0x105a023c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a023c (vtable 0x105a023c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a023c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"

/* WARNING: Struct "cls_105a023c": ignoring multiple overlapping fields */

void cls_105a023c_delete(cls_105a023c *param_1,uint param_2)

{
  if (param_1 != (cls_105a023c *)0x0) {
    param_1->field_0x4 = 0x105a023c/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a0264/*ROM*/);
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
