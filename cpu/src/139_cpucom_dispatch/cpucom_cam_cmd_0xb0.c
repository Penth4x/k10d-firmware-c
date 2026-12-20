/* @k10d cpucom_cam_cmd_0xb0 @ 0x10463146
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the input pointer, its next element, and fixed constants 0x2a, 0,
 *   and 0.
 * summary:
 *   The function takes a single pointer argument and immediately calls
 *   cpucom_cam_send_cmd. It passes the pointer as the first argument, the
 *   pointer incremented by one as the second argument, and the constants 0x2a, 0, and 0 as
 *   the remaining arguments. It returns the result of this call directly. The specific role
 *   of cpucom_cam_send_cmd is unknown, so the subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xb0(int *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x2a,(void *)0x0,0);
  return iVar1;
}
