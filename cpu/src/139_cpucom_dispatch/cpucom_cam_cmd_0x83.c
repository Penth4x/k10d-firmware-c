/* @k10d cpucom_cam_cmd_0x83 @ 0x10462c8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Wraps a second argument on the stack and forwards it to a helper function.
 * summary:
 *   Stores param_2 into a local stack variable, then calls cpucom_cam_send_cmd
 *   with param_1, param_1+1, the constant 3, a pointer to the stack variable, and 0.
 *   Returns the helper's result directly. The role of cpucom_cam_send_cmd is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x83(int *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,3,(char *)((int)&uStack_4 + 3),0);
  return iVar1;
}
