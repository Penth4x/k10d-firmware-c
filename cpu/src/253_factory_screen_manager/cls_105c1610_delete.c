/* @k10d cls_105c1610_delete @ 0x104e7f8a
 * name: verified (structural evidence: stores vtable 0x105c1610 to *this; heap_free(this) under (param_2 & 1))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c1610 (vtable 0x105c1610): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c1610 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_metering_sensor_ops.h"
#include "rtos_event_flag.h"
#include "object_base.h"
#include "rtos_msg_task.h"
#include "shooting_mode_ctx_ops.h"

void cls_105c1610_delete(cls_105c1610 *param_1,uint param_2)

{
  if (param_1 != (cls_105c1610 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c1610/*ROM*/);
    param_1->field_0x4 = 0x105c1668/*ROM*/;
    param_1->field_0x8 = 0x105c1680/*ROM*/;
    param_1->field_0xc = 0x105c16a0/*ROM*/;
    ((uint32_t *)&(param_1->field_0x10))[4] = (uint32_t)((void *)0x105c16c0/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x188), 2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0x3c,2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    client_handler_base_delete((ClientHandlerBase *)(void *)(&param_1->base_1059e4b0), 0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
