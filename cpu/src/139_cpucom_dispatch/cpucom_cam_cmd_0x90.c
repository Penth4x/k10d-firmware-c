/* @k10d cpucom_cam_cmd_0x90 @ 0x10462e64
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x10, NULL, and 0,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with four fixed arguments: the next pointer
 *   (param_1 + 1), the constant 0x10, a null pointer, and zero. It returns the callee's
 *   return value directly. No other side effects or global accesses are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x90(int *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x10,(void *)0x0,0);
  return iVar1;
}
