/* @k10d cpucom_cam_cmd_0x82 @ 0x10462c64
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Sets a boolean flag at offset 4 of the structure pointed to by param_1.
 * summary:
 *   The function calls cpucom_cam_send_cmd with the base pointer, a pointer to
 *   the second field (offset 4), a length of 2, and a local variable containing the boolean
 *   result of param_2 != 0. It returns the result of the callee. The role of
 *   cpucom_cam_send_cmd is unknown, but the arguments suggest a generic memory
 *   write or field update operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x82(int *param_1,int param_2)

{
  int iVar1;
  uint8_t uStack_9;
  
  uStack_9 = param_2 != 0;
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,2,&uStack_9,0);
  return iVar1;
}
