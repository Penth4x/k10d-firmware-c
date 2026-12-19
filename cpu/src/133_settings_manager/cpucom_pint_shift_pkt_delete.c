/* @k10d cpucom_pint_shift_pkt_delete @ 0x1045f5b2
 * name: verified (structural evidence: stores vtable 0x105a6b4c to *this; heap_free(this) under (param_2 & 1))
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6b4c (vtable 0x105a6b4c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6b4c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_pint_shift_pkt_delete(cls_105a6b4c *param_1,uint param_2)

{
  if (param_1 != (cls_105a6b4c *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105a6b4c/*ROM*/;
    reset_vtable_and_free_if_flagged_10496932((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
