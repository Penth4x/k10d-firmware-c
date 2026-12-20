/* @k10d cpucom_cam_cmd_0xb7 @ 0x10463212
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Invokes cpucom_cam_send_cmd with param_1, param_1+1, 0x31, NULL, and 0,
 *   returning the result.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with four fixed arguments. It returns the value
 *   produced by the callee directly. No other side effects or memory accesses are visible
 *   in this function.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xb7(int *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x31,(void *)0x0,0);
  return iVar1;
}
