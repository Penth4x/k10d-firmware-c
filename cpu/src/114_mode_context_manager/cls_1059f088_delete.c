/* @k10d cls_1059f088_delete @ 0x1043032e
 * name: verified (structural evidence: stores vtable 0x1059f088 to *this; heap_free(this) under (param_2 & 1))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f088 (vtable 0x1059f088): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f088 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_semaphore.h"
#include "object_base.h"
#include "rtos_task.h"
#include "rtos_alarm.h"
#include "rtos_mailbox.h"

/* WARNING: Instruction at (ram,0x10430340) overlaps instruction at (ram,0x1043033e)
    */

void cls_1059f088_delete(cls_1059f088 *param_1, uint param_2)

{
  if (param_1 != (cls_1059f088 *)0x0) {
    param_1->field_0x0 = 0x1059f088/*ROM*/;
    param_1->field_0x4 = 0x1059f0e8/*ROM*/;
    param_1->field_0x18 = 0x1059f108/*ROM*/;
    param_1->field_0x1c = 0x1059f120/*ROM*/;
    param_1->field_0x20 = 0x1059f140/*ROM*/;
    param_1->field_0x28 = 0x1059f158/*ROM*/;
    rtos_semaphore_delete((RtosSemaphore *)(void *)(uintptr_t)(((char *)param_1 + 0x90)), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x84)), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x7c)), 2);
    rtos_semaphore_delete((RtosSemaphore *)(void *)(uintptr_t)(((char *)param_1 + 0x74)), 2);
    rtos_semaphore_delete((RtosSemaphore *)(void *)(uintptr_t)(((char *)param_1 + 0x6c)), 2);
    rtos_mailbox_delete((RtosMailbox *)((char *)param_1 + 0x64),2);
    cls_1059e298_delete((cls_1059e298 *)((char *)param_1 + 0x44), 2);
    rtos_alarm_delete((RtosAlarm *)((char *)param_1 + 0x24),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    ui_event_iface_base_delete((UiEventIfaceBase *)(void *)(&param_1->base_1059e490), 0);
    rtos_task_delete((RtosTask *)((char *)param_1 + 0x8),0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
