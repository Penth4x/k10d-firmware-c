/* @k10d cls_105b9674_delete @ 0x104ce768
 * name: verified (structural evidence: stores vtable 0x105b9674 to *this; heap_free(this) under (param_2 & 1))
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9674 (vtable 0x105b9674): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9674 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "dcf_reply_buf.h"

void cls_105b9674_delete(cls_105b9674 *param_1,uint param_2)

{
  if (param_1 != (cls_105b9674 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b9674/*ROM*/);
    param_1->field_0x4 = 0x105b96ac/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105b96c4/*ROM*/);
    dcf_reply_buf_delete((DcfReplyBuf *)&param_1->field_0x38,2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x24), 2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
