/* @k10d cpucom_cam_cmd_0xb8 @ 0x1046322a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value from param_2 into a buffer at offset 0x32 via a helper function.
 * summary:
 *   The function splits the 32-bit param_2 into two bytes (low and high) and stores them on
 *   the stack. It then calls cpucom_cam_send_cmd with param_1, param_1+1, the
 *   offset 0x32 (decimal 50), the stack address containing the bytes, and 0. The return
 *   value of the callee is returned directly. The specific role of
 *   cpucom_cam_send_cmd is unknown, but the pattern suggests a generic memory or
 *   buffer write operation at a fixed offset.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xb8(int *param_1,uint32_t param_2)

{
  int iVar1;
  uint8_t auStack_a[2];
  
  auStack_a[1] = (uint8_t)param_2;
  auStack_a[0] = (uint8_t)((uint)param_2 >> 8);
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x32,&auStack_a[0],0);
  return iVar1;
}
