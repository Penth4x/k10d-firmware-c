/* @k10d cpucom_cam_cmd_0x92 @ 0x10462e94
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Packs a 16-bit value from param_2 into a stack buffer and passes it to
 *   cpucom_cam_send_cmd with a fixed length of 0x12.
 * summary:
 *   The function extracts the low and high bytes of param_2 into local stack variables
 *   auStack_a[1] and auStack_a[0]. It then calls cpucom_cam_send_cmd with param_1,
 *   param_1 + 1, the constant 0x12, a pointer to the stack buffer, and param_3. The return
 *   value of the callee is returned directly. The specific role of
 *   cpucom_cam_send_cmd is unknown, so the broader subsystem context cannot be
 *   determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0x92(int *param_1,uint32_t param_2,int param_3)

{
  int iVar1;
  uint8_t auStack_a[2];
  
  auStack_a[0] = (uint8_t)((uint)param_2 >> 8);
  auStack_a[1] = (uint8_t)param_2;
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x12,&auStack_a[0],param_3);
  return iVar1;
}
