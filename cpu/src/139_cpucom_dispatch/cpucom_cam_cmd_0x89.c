/* @k10d cpucom_cam_cmd_0x89 @ 0x10462d66
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 9, NULL, and 0, returning
 *   the result.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer as the first argument, the next
 *   pointer (param_1 + 1) as the second, the constant 9 as the third, a null pointer as the
 *   fourth, and 0 as the fifth. It returns the value from the callee directly. The specific
 *   role of cpucom_cam_send_cmd is unknown, so the subsystem cannot be
 *   determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x89(int *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,9,(void *)0x0,0);
  return iVar1;
}
