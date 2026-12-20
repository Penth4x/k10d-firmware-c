/* @k10d cpucom_cam_cmd_0xa3 @ 0x1046307c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x23, NULL, and 0.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer itself as the first argument, the
 *   next pointer as the second, the constant 0x23 as the third, a NULL pointer as the
 *   fourth, and 0 as the fifth. No other operations or side effects are visible in this
 *   function.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_cam_cmd_0xa3(int *param_1)

{
  cpucom_cam_send_cmd(param_1,param_1 + 1,0x23,(void *)0x0,0);
  return;
}
