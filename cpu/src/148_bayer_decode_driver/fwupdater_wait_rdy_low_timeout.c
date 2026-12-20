/* @k10d fwupdater_wait_rdy_low_timeout @ 0x10468e0c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Resets a sub-object, waits in a loop for a status flag to clear, then finalizes the
 *   parent object.
 * summary:
 *   The function takes a parent object pointer and operates on a sub-object located at
 *   offset 0x244. It first calls cpucom_poll_timeout_rst_low on the sub-object, then calls
 *   fwupdater_timer_start_ms on the parent with argument 10. It enters a loop
 *   checking a status value from cpucom_poll_timeout_rdy_is_high on the sub-object; if the
 *   status is non-zero, it calls fwupdater_timer_expired on the parent and re-
 *   checks the status until it becomes zero. Finally, it calls
 *   fwupdater_timer_stop on the parent. The specific subsystem is not
 *   identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_poll_timeout.h"

void fwupdater_wait_rdy_low_timeout(void *param_1)

{
  int iVar1;
  
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)param_1 + 0x244)));
  fwupdater_timer_start_ms(param_1,10);
  iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  while ((iVar1 != 0 && (iVar1 = fwupdater_timer_expired((int)param_1), iVar1 == 0))) {
    iVar1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)(*(int *)((int)param_1 + 0x244)));
  }
  fwupdater_timer_stop(param_1);
  return;
}
