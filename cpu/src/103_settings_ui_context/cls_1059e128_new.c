/* @k10d cls_1059e128_new @ 0x10426e96
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x1059e128; returns param_1)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e128 (vtable 0x1059e128, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x1059e128; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "event_flag_waiter.h"
#include "rtos_task.h"
#include "menu_state_iface.h"

uint32_t * cls_1059e128_new(void *obj)

{
  uint32_t *arr;

  if ((obj != (void *)0x0) ||
     (obj = heap_alloc((void *)0x40), obj != (void *)0x0)) {
    arr = (uint32_t *)obj;
    cls_1059e100_new(obj);
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(arr + 1)));
    event_flag_waiter_new((EventFlagWaiter *)(void *)((cls_1059e3b0 *)(arr + 2)));
    rtos_task_new((RtosTask *)(arr + 7));
    ui_event_iface_base_new((UiEventIfaceBase *)(void *)((cls_1059e490 *)(arr + 0xc)));
    menu_state_iface_new((MenuStateInterface *)(arr + 0xd));
    arr[0]  = (uint32_t)&DAT_1059e128/*ROM*/;
    arr[1]  = (uint32_t)&DAT_1059e1c0/*ROM*/;
    arr[6]  = (uint32_t)&DAT_1059e1e0/*ROM*/;
    arr[0xb]= (uint32_t)&DAT_1059e210/*ROM*/;
    arr[0xc]= (uint32_t)&DAT_1059e228/*ROM*/;
    arr[0xd]= (uint32_t)&DAT_1059e248/*ROM*/;
    arr[0xe]= 0;
    arr[0xf]= 0;
  }
  return obj;
}
