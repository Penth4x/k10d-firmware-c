/* @k10d cpucom_cam_cmd_0xa1 @ 0x10463038
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Stores param_2 into a local 2-byte buffer and passes it to
 *   cpucom_cam_send_cmd with fixed arguments.
 * summary:
 *   The function places the low and high bytes of param_2 into a stack buffer
 *   (auStack_a[0]/auStack_a[1]). It then calls cpucom_cam_send_cmd with param_1,
 *   param_1+1, the constant 0x21, a pointer to the stack buffer, and 0. The role of
 *   cpucom_cam_send_cmd is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_cam_cmd_0xa1(int *param_1,uint32_t param_2)

{
  uint8_t auStack_a[2];
  
  auStack_a[1] = (uint8_t)param_2;
  auStack_a[0] = (uint8_t)((uint)param_2 >> 8);
  cpucom_cam_send_cmd(param_1,param_1 + 1,0x21,&auStack_a[0],0);
  return;
}
