/* @k10d cls_1061e0fc_delete @ 0x10531284
 * name: verified (structural evidence: stores vtable 0x1061e0fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e0fc (vtable 0x1061e0fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e0fc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_msg_task.h"

void cls_1061e0fc_delete(cls_1061e0fc *param_1,uint param_2)

{
  if (param_1 != (cls_1061e0fc *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e0fc);
    ((uint32_t *)&(param_1->field_0x4))[4] = (uint32_t)((void *)0x1061e12c);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
