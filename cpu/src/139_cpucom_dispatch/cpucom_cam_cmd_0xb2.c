/* @k10d cpucom_cam_cmd_0xb2 @ 0x1046318e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x2c, NULL, and 0,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with a fixed offset pointer (param_1 + 1), the
 *   constant 0x2c (44), a NULL pointer, and 0. It returns the callee's return value
 *   directly. The role of cpucom_cam_send_cmd is unknown, so the specific
 *   subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xb2(int *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x2c,(void *)0x0,0);
  return iVar1;
}
