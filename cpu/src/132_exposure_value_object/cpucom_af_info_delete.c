/* @k10d cpucom_af_info_delete @ 0x1045f408
 * name: verified (structural evidence: stores vtable 0x105a6b04 to *this; heap_free(this) under (param_2 & 1))
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6b04 (vtable 0x105a6b04): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6b04 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_af_info_delete(cls_105a6b04 *param_1,uint param_2)

{
  if (param_1 != (cls_105a6b04 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105a6b04/*ROM*/;
    reset_vtable_and_free_if_flagged_10496932((void *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
