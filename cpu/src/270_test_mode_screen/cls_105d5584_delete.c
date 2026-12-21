/* @k10d cls_105d5584_delete @ 0x1050d316
 * name: verified (structural evidence: stores vtable 0x105d5584 to *this; heap_free(this) under (param_2 & 1))
 * unit: 270_test_mode_screen (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5584 (vtable 0x105d5584): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5584 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_msg_task.h"

void cls_105d5584_delete(cls_105d5584 *param_1,uint param_2)

{
  if (param_1 != (cls_105d5584 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_105d5584/*ROM*/);
    param_1->field_0x4 = (uintptr_t)(&DAT_105d55cc/*ROM*/);
    param_1->field_0x8 = (uintptr_t)(&DAT_105d55e4/*ROM*/);
    ((uint32_t *)&(param_1->field_0xc))[4] = (uint32_t)(&DAT_105d5604/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x68), 2);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x60, 2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
