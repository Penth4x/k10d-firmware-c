/* @k10d cpucom_body_status_delete @ 0x1045fed8
 * name: verified (structural evidence: stores vtable 0x105a6d8c to *this; heap_free(this) under (param_2 & 1))
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6d8c (vtable 0x105a6d8c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6d8c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_body_status_delete(cls_105a6d8c *param_1,uint param_2)
{
  if (param_1 != (cls_105a6d8c *)0x0) {
    uint32_t ret;
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105a6d8c/*ROM*/;
    ret = (uint32_t)reset_vtable_and_free_if_flagged_10496932((void *)param_1,0);
    if ((param_2 & 1) != 0) {
      return heap_free((void *)param_1);
    }
    return ret;
  }
  return (uint32_t)param_1;
}
