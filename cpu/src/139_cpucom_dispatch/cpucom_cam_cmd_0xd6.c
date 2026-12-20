/* @k10d cpucom_cam_cmd_0xd6 @ 0x10463608
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, constant 0x4e, a stack
 *   pointer, and param_3.
 * summary:
 *   This function is a thin wrapper that constructs a stack argument (param_2) and invokes
 *   cpucom_cam_send_cmd. It passes the first argument twice (as the first and
 *   second parameters, with the second offset by 4 bytes), a fixed constant 0x4e, a pointer
 *   to the stack variable, and the third argument. The return value of the callee is
 *   returned directly. The specific role of cpucom_cam_send_cmd is unknown, so
 *   the camera subsystem context cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xd6(int *param_1,uint32_t param_2,int param_3)

{
  int iVar1;
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x4e,(char *)((int)&uStack_4 + 3),param_3);
  return iVar1;
}
