/* @k10d cpucom_cam_cmd_0xc2 @ 0x10463364
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x3c, NULL, and param_2,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards two arguments to cpucom_cam_send_cmd,
 *   inserting the constant 0x3c as the third argument and NULL as the fourth. The return
 *   value of the callee is passed directly back to the caller. No other side effects or
 *   state modifications are visible in this function.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xc2(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x3c,(void *)0x0,param_2);
  return iVar1;
}
