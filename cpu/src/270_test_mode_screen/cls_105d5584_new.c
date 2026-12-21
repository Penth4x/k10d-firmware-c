/* @k10d cls_105d5584_new @ 0x1050d244
 * name: verified (structural evidence: heap_alloc(0x84) when NULL; stores vtable 0x105d5584; returns param_1)
 * unit: 270_test_mode_screen (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d5584 (vtable 0x105d5584, 0x84 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x84) when NULL; stores vtable 0x105d5584; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_msg_task.h"

uint32_t * cls_105d5584_new(uint32_t *obj)

{
  if ((obj != (uint32_t *)0x0) ||
     (obj = (uint32_t *)heap_alloc((void *)0x84), obj != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(obj));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(obj + 1));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(obj + 2)));
    rtos_msg_task_new((RtosMsgTask *)(obj + 3));
    *obj = (uintptr_t)(&DAT_105d5584/*ROM*/);
    obj[1] = (uintptr_t)(&DAT_105d55cc/*ROM*/);
    obj[2] = (uintptr_t)(&DAT_105d55e4/*ROM*/);
    obj[7] = (uintptr_t)(&DAT_105d5604/*ROM*/);
    obj[10] = 0;
    obj[0xb] = 0;
    obj[0xc] = 0;
    obj[0xd] = 0;
    obj[0xe] = 0;
    obj[0xf] = 0;
    obj[0x10] = 0;
    obj[0x11] = 0;
    obj[0x12] = 0;
    obj[0x13] = 0;
    obj[0x14] = 0;
    obj[0x15] = 0;
    obj[0x16] = 0;
    obj[0x17] = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(obj + 0x18)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(obj + 0x1a)));
    *(uint8_t *)(obj + 0x20) = 0;
    *(uint8_t *)((int)obj + 0x81) = 0;
  }
  return obj;
}
