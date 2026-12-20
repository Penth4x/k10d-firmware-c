/* @k10d cpucom_cam_cmd_0x9b @ 0x10462f9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Invokes cpucom_cam_send_cmd with param_1, param_1+1, 0x1b, NULL, and 0,
 *   returning its result.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with four fixed arguments. It returns the value
 *   produced by the callee directly. No other side effects or memory accesses are visible
 *   in this function.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x9b(int *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x1b,(void *)0x0,0);
  return iVar1;
}
