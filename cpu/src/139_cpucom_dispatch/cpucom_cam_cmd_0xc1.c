/* @k10d cpucom_cam_cmd_0xc1 @ 0x1046334c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x3b, NULL, and param_2,
 *   returning its result.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   cpucom_cam_send_cmd. It passes param_1 as the first argument, param_1 + 1 as
 *   the second, the constant 0x3b as the third, a NULL pointer as the fourth, and param_2
 *   as the fifth. The return value of cpucom_cam_send_cmd is returned directly.
 *   The specific role of cpucom_cam_send_cmd is unknown, so the camera subsystem
 *   context cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xc1(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x3b,(void *)0x0,param_2);
  return iVar1;
}
