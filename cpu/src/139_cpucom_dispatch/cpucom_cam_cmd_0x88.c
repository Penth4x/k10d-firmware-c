/* @k10d cpucom_cam_cmd_0x88 @ 0x10462d42
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes two bytes from param_2 into the second word of the structure pointed to by
 *   param_1 via a helper.
 * summary:
 *   The function places param_2 on the stack and calls cpucom_cam_send_cmd with
 *   param_1, param_1+1, a length of 8, a pointer to the stack variable, and 0. It returns
 *   the result of the helper call. The specific role of cpucom_cam_send_cmd is
 *   unknown, so the exact data being written cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x88(int *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,8,(char *)((int)&uStack_4 + 3),0);
  return iVar1;
}
