/* @k10d cpucom_cam_cmd_0x8b @ 0x10462da8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, constant 0xb, a stack
 *   pointer offset, and 0.
 * summary:
 *   The function stores param_2 on the stack, then invokes cpucom_cam_send_cmd
 *   with five arguments: param_1, param_1 + 1, the constant 0xb, a pointer to a stack
 *   location (offset by 3 bytes), and 0. It returns the result of that call directly. The
 *   specific role of cpucom_cam_send_cmd is unknown, so the behavior is
 *   described mechanically as a wrapper around that call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x8b(int *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0xb,(char *)((int)&uStack_4 + 3),0);
  return iVar1;
}
