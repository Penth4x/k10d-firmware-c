/* @k10d service_ctrl_mgr_delete @ 0x10470ea2
 * name: verified (structural evidence: stores vtable 0x105a97bc to *this; heap_free(this) under (param_2 & 1))
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a97bc (vtable 0x105a97bc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a97bc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void service_ctrl_mgr_delete(cls_105a97bc *param_1,uint param_2)

{
  if (param_1 != (cls_105a97bc *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105a97bc/*ROM*/;
    service_ctrl_mgr_destroy_ctrl(param_1);
    reset_vtable_and_free_if_owned_1042792a((uint32_t *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
