/* @k10d cpucom_cam_cmd_0xa0 @ 0x10463016
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Passes a 16-bit value from param_2 to cpucom_cam_send_cmd along with param_1
 *   and fixed constants.
 * summary:
 *   The function stores the low and high bytes of param_2 into a local stack buffer. It
 *   then calls cpucom_cam_send_cmd with param_1, param_1+1, the constant 0x20, a
 *   pointer to the stack buffer, and 0. The return value of the callee is returned
 *   directly. The specific role of cpucom_cam_send_cmd is unknown, so the
 *   behavior is described mechanically.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xa0(int *param_1,uint32_t param_2)

{
  int iVar1;
  uint8_t auStack_a[2];
  
  auStack_a[1] = (uint8_t)param_2;
  auStack_a[0] = (uint8_t)((uint)param_2 >> 8);
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x20,&auStack_a[0],0);
  return iVar1;
}
