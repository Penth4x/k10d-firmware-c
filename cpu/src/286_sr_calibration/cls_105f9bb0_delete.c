/* @k10d cls_105f9bb0_delete @ 0x1052b60e
 * name: verified (structural evidence: stores vtable 0x105f9bb0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f9bb0 (vtable 0x105f9bb0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f9bb0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_semaphore.h"

void cls_105f9bb0_delete(cls_105f9bb0 *param_1,uint param_2)

{
  if (param_1 != (cls_105f9bb0 *)0x0) {
    param_1->field_0x0 = (uint32_t)0x105f9bb0/*ROM*/;
    rtos_semaphore_delete((RtosSemaphore *)(void *)&param_1->field_0x4, 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
