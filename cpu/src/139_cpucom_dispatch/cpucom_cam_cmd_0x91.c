/* @k10d cpucom_cam_cmd_0x91 @ 0x10462e7c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x11, NULL, and 0,
 *   returning its result.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer and the next pointer (param_1 +
 *   1) as the first two arguments, followed by the constant 0x11, a NULL pointer, and 0.
 *   The return value of the callee is returned directly. No other side effects or global
 *   accesses are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x91(int *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x11,(void *)0x0,0);
  return iVar1;
}
