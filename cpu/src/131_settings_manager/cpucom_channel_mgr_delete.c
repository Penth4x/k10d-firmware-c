/* @k10d cpucom_channel_mgr_delete @ 0x1045dcc6
 * name: verified (structural evidence: stores vtable 0x105a5da4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 131_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a5da4 (vtable 0x105a5da4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a5da4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_channel_mgr_delete(cls_105a5da4 *param_1,uint param_2)

{
  if (param_1 != (cls_105a5da4 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105a5da4/*ROM*/;
    cpucom_channel_mgr_release_channels(param_1);
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
