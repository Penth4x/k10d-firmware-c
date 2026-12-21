/* @k10d cls_105b979c_delete @ 0x104cefec
 * name: verified (structural evidence: stores vtable 0x105b979c to *this; heap_free(this) under (param_2 & 1))
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b979c (vtable 0x105b979c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b979c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "async_listener_slot.h"

void cls_105b979c_delete(cls_105b979c *param_1,uint param_2)

{
  if (param_1 != (cls_105b979c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b979c/*ROM*/);
    param_1->field_0x14 = 0x105b97cc/*ROM*/;
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x20,2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x18), 2);
    rtos_task_delete((RtosTask *)(&param_1->field_0x4),0);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
