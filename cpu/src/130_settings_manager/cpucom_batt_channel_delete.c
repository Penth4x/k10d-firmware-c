/* @k10d cpucom_batt_channel_delete @ 0x1045ced6
 * name: verified (structural evidence: stores vtable 0x105a5cb4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a5cb4 (vtable 0x105a5cb4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a5cb4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_batt_channel_delete(cls_105a5cb4 *param_1, uint param_2)

{
  if (param_1 != (cls_105a5cb4 *)0x0) {
    param_1->field_0x0 = 0x105a5cb4/*ROM*/;
    param_1->field_0x4 = 0x105a5d44/*ROM*/;
    cls_105a2be0_delete(((char *)param_1 + 0x54),2);
    cpucom_batt_info_delete((cls_105a5d5c *)((char *)param_1 + 0x48), 2);
    cls_105a7bf0_delete(&param_1->base_105a7bf0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
