/* @k10d cpucom_cam_cmd_0xa8 @ 0x10463110
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, a pointer offset by 4, a size of
 *   0x28, a stack pointer, and 0.
 * summary:
 *   The function stores param_2 on the stack and then invokes
 *   cpucom_cam_send_cmd. The arguments passed are param_1, param_1 + 1 (which is
 *   +4 bytes), the constant 0x28, a pointer to the stack location of param_2 (adjusted by 3
 *   bytes), and 0. The role of cpucom_cam_send_cmd is unknown, so the specific
 *   behavior is a wrapper around that call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_cam_cmd_0xa8(int *param_1,uint32_t param_2)

{
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  cpucom_cam_send_cmd(param_1,param_1 + 1,0x28,(char *)((int)&uStack_4 + 3),0);
  return;
}
