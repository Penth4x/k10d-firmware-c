/* @k10d cls_1061e19c_delete @ 0x10531920
 * name: verified (structural evidence: stores vtable 0x1061e19c to *this; heap_free(this) under (param_2 & 1))
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e19c (vtable 0x1061e19c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e19c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
#include "rtos_event_flag.h"
void cls_1061e19c_delete(cls_1061e19c *param_1,uint param_2)

{
  if (param_1 != (cls_1061e19c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e19c);
    param_1->field_0x4 = 0x1061e1cc;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0xc), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
