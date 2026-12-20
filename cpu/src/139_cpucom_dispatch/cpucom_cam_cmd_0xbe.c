/* @k10d cpucom_cam_cmd_0xbe @ 0x104632f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with a zeroed local flag and a value from
 *   return_r4_passthrough_10463852.
 * summary:
 *   Initializes a local 4-byte variable to 0. Calls return_r4_passthrough_10463852 to
 *   obtain a pointer. Calls cpucom_cam_send_cmd passing param_1, param_1+1,
 *   0x38, the pointer from return_r4_passthrough_10463852, and the zeroed local variable.
 *   Returns the result of cpucom_cam_send_cmd.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xbe(int *param_1, uint32_t param_2)

{
  void *pvVar1;
  int iVar2;
  int *piVar3;
  uint8_t local_10 [4];
  
  piVar3 = (int *)local_10;
  pvVar1 = (void *)return_r4_passthrough_10463852(param_2);
  *piVar3 = 0;
  iVar2 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x38,pvVar1,*piVar3);
  return iVar2;
}
