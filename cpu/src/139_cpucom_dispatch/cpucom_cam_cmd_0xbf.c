/* @k10d cpucom_cam_cmd_0xbf @ 0x10463316
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, constant 0x39, a stack-
 *   derived pointer, and 0.
 * summary:
 *   The function constructs a small stack frame holding param_2 and passes a pointer to it
 *   (offset by 3) as the fourth argument to cpucom_cam_send_cmd. It also passes
 *   param_1 and param_1+1 as the first two arguments, along with the constant 0x39 and 0.
 *   The return value of the callee is returned directly. The specific role of
 *   cpucom_cam_send_cmd is unknown, so the subsystem is not determinable.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xbf(int *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x39,(char *)((int)&uStack_4 + 3),0);
  return iVar1;
}
