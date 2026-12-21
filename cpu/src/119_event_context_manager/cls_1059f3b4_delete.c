/* @k10d cls_1059f3b4_delete @ 0x10433a60
 * name: verified (structural evidence: stores vtable 0x1059f3b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 119_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f3b4 (vtable 0x1059f3b4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f3b4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"

void cls_1059f3b4_delete(cls_1059f3b4 *param_1, uint param_2)

{
  if (param_1 != (cls_1059f3b4 *)0x0) {
    param_1->field_0x0 = 0x1059f3b4/*ROM*/;
    param_1->field_0x4 = 0x1059f3f4/*ROM*/;
    param_1->field_0x8 = 0x1059f40c/*ROM*/;
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(((char *)param_1 + 0x48)), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x38)), 2);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
