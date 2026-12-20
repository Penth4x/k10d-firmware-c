/* @k10d cpucom_ctrl_channel_delete @ 0x10461066
 * name: verified (structural evidence: stores vtable 0x105a7230 to *this; heap_free(this) under (param_2 & 1))
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7230 (vtable 0x105a7230): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7230 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_ctrl_channel_delete(cls_105a7230 *param_1, uint param_2)

{
  if (param_1 != (cls_105a7230 *)0x0) {
    param_1->field_0x0 = 0x105a7230/*ROM*/;
    param_1->field_0x4 = 0x105a72c0/*ROM*/;
    cls_105a2be0_delete(((char *)param_1 + 0x48),2);
    cls_105a7bf0_delete(&param_1->base_105a7bf0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
