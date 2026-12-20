/* @k10d cpucom_cam_cmd_0x9f @ 0x10462ffe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x1f, NULL, and 0,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with four fixed arguments: the next pointer
 *   (param_1 + 1), the constant 0x1f (31), a NULL pointer, and 0. It returns the callee's
 *   return value directly. The specific role of cpucom_cam_send_cmd is unknown,
 *   so the wrapper's behavior is purely mechanical forwarding.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x9f(int *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x1f,(void *)0x0,0);
  return iVar1;
}
