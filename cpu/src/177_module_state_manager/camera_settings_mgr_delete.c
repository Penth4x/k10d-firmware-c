/* @k10d camera_settings_mgr_delete @ 0x104854c2
 * name: verified (structural evidence: stores vtable 0x105ab92c to *this; heap_free(this) under (param_2 & 1))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab92c (vtable 0x105ab92c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab92c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void camera_settings_mgr_delete(cls_105ab92c *param_1,uint param_2)

{
  if (param_1 != (cls_105ab92c *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105ab92c/*ROM*/;
    camera_settings_mgr_stop(param_1);
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
