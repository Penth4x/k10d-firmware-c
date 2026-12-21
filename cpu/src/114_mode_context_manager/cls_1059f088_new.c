/* @k10d cls_1059f088_new @ 0x104301ec
 * name: verified (structural evidence: heap_alloc(0xa8) when NULL; stores vtable 0x1059f088; returns param_1)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f088 (vtable 0x1059f088, 0xa8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xa8) when NULL; stores vtable 0x1059f088; returns param_1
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

uint32_t * cls_1059f088_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xa8), param_1 != (uint32_t *)0x0)) {
    cls_1059e100_new(param_1);
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(param_1 + 1)));
    rtos_task_new((RtosTask *)(param_1 + 2));
    ui_event_iface_base_new((UiEventIfaceBase *)(void *)((cls_1059e490 *)(param_1 + 7)));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 8));
    rtos_alarm_new((RtosAlarm *)(param_1 + 9));
    *param_1 = 0x1059f088/*ROM*/;
    param_1[1] = 0x1059f0e8/*ROM*/;
    param_1[6] = 0x1059f108/*ROM*/;
    param_1[7] = 0x1059f120/*ROM*/;
    param_1[8] = 0x1059f140/*ROM*/;
    param_1[10] = 0x1059f158/*ROM*/;
    *(uint8_t *)(param_1 + 0xb) = 0;
    *(uint8_t *)((int)param_1 + 0x2d) = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    *(uint8_t *)(param_1 + 0x10) = 0;
    *(uint8_t *)((int)param_1 + 0x41) = 1;
    cls_1059e298_new((cls_1059e298 *)(param_1 + 0x11));
    rtos_mailbox_new((RtosMailbox *)(param_1 + 0x19));
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)(param_1 + 0x1b)));
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)(param_1 + 0x1d)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x1f)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x21)));
    *(uint8_t *)(param_1 + 0x23) = 0;
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)(param_1 + 0x24)));
    param_1[0x26] = 0;
    *(uint8_t *)(param_1 + 0x27) = 0;
    *(uint8_t *)((int)param_1 + 0x9d) = 0;
    *(uint8_t *)((int)param_1 + 0x9e) = 0;
    param_1[0x28] = 0;
    *(uint8_t *)(param_1 + 0x29) = 0;
  }
  return param_1;
}
