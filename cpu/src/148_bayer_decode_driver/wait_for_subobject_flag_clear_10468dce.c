/* @k10d wait_for_subobject_flag_clear_10468dce @ 0x10468dce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a reset helper on a sub-object then polls a getter until it returns zero.
 * summary:
 *   The function takes a parent object pointer, dereferences the field at offset 0x244 to
 *   get a sub-object, and passes it to cpucom_poll_timeout_rst_low. It then enters a loop
 *   calling cpucom_poll_timeout_rdy_is_high on the same sub-object until the return value
 *   is 0. The specific roles of the sub-object and the two helper functions are unknown,
 *   but the pattern is a standard wait-for-condition loop.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_poll_timeout.h"

void wait_for_subobject_flag_clear_10468dce(void *param_1)

{
  int iVar1;
  
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)param_1 + 0x244)));
  iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  while (iVar1 != 0) {
    iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  }
  return;
}
