/* @k10d cpucom_cam_cmd_0xa7 @ 0x104630f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Stores param_2 on the stack and calls cpucom_cam_send_cmd with param_1, a
 *   derived pointer, 0x27, and a stack address.
 * summary:
 *   The function places its second argument into a local stack variable. It then invokes
 *   cpucom_cam_send_cmd, passing param_1 as the first argument, param_1+1 as the
 *   second, the constant 0x27 as the third, a pointer to the stack variable (offset by 3)
 *   as the fourth, and 0 as the fifth. The role of cpucom_cam_send_cmd is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_cam_cmd_0xa7(int *param_1,uint32_t param_2)

{
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  cpucom_cam_send_cmd(param_1,param_1 + 1,0x27,(char *)((int)&uStack_4 + 3),0);
  return;
}
