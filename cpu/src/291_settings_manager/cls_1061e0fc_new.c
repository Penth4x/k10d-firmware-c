/* @k10d cls_1061e0fc_new @ 0x10531234
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x1061e0fc; returns param_1)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e0fc (vtable 0x1061e0fc, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x1061e0fc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_msg_task.h"

uint32_t * cls_1061e0fc_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x24), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 1)));
    *param_1 = 0x1061e0fc;
    param_1[5] = 0x1061e12c;
    param_1[8] = 0;
  }
  return param_1;
}
