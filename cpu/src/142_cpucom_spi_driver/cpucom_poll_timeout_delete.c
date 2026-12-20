/* @k10d cpucom_poll_timeout_delete @ 0x10466ace
 * name: verified (structural evidence: stores vtable 0x105a7df8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7df8 (vtable 0x105a7df8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7df8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Struct "cls_105a7df8": ignoring multiple overlapping fields */

void cpucom_poll_timeout_delete(cls_105a7df8 *param_1,uint param_2)

{
  if (param_1 != (cls_105a7df8 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105a7df8/*ROM*/);
    *(uint32_t *)&param_1->field_0x4 = 0x105a7e40/*ROM*/;
    param_1->field_0x10 = (uintptr_t)((void *)0x105a7e68/*ROM*/);
    ((uint32_t *)&(param_1->field_0x14))[0] = (uint32_t)((void *)0x105a7e80/*ROM*/);
    reset_vtable_and_free_if_owned_10428142(&param_1->base_1059e458,0);
    cls_105a2a8c_delete(&param_1->field_0xc,0);
    cls_1059e408_delete((cls_1059e408 *)&param_1->field_0x4,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
