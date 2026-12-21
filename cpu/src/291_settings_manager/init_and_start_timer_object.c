/* @k10d init_and_start_timer_object @ 0x10531a24
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a timer object field and conditionally starts a timer if a setup call
 *   succeeds.
 * summary:
 *   The function calls eventflag_clr_flg to initialize the field at offset 0xc of the
 *   object passed in param_1. It then calls cpucom_ctrl_cmd_0x7f with
 *   fields at offsets 8 and 4. If cpucom_ctrl_cmd_0x7f returns non-zero,
 *   it calls twai_flg_obj to set a flag or start a timer associated with the object. The
 *   return value of cpucom_ctrl_cmd_0x7f is returned to the caller.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "cpucom_ctrl_channel.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int init_and_start_timer_object(int param_1)

{
  int iVar1;
  
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0xc)), 1);
  iVar1 = cpucom_ctrl_cmd_0x7f((CpucomCtrlChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 8))), (char *)(param_1 + 4));
  if (iVar1 != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0xc)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  }
  return iVar1;
}
