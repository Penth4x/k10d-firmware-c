/* @k10d cpucom_cam_cmd_0x9e @ 0x10462fe6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x1e, NULL, and 0,
 *   returning the result.
 * summary:
 *   This function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer and the next integer in memory as
 *   the first two arguments, followed by the constant 0x1e (30), a null pointer, and zero.
 *   The return value of the callee is passed directly back to the caller.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x9e(int *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x1e,(void *)0x0,0);
  return iVar1;
}
