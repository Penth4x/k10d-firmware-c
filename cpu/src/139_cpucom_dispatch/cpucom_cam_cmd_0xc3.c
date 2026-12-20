/* @k10d cpucom_cam_cmd_0xc3 @ 0x1046337c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a 0x3d-length buffer, then combines two stack bytes into a ushort
 *   result.
 * summary:
 *   Invokes cpucom_cam_send_cmd with param_1, param_1+1, length 0x3d, a null
 *   pointer, and a 2-byte stack buffer. If that call returns non-zero, it calls
 *   pack_two_byte_value_10465228 with param_1 and the two stack bytes, storing the
 *   resulting ushort into *param_2. Returns the status from the first helper. The specific
 *   subsystem is not identifiable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_cam_cmd_0xc3(int *param_1,ushort *param_2)

{
  int iVar1;
  ushort uVar2;
  byte auStack_a[2];
  
  iVar1 = cpucom_cam_send_cmd(param_1,param_1 + 1,0x3d,(void *)0x0,(int)&auStack_a[0]);
  if (iVar1 != 0) {
    uVar2 = pack_two_byte_value_10465228(param_1,(ushort)auStack_a[1],(ushort)auStack_a[0]);
    *param_2 = uVar2;
  }
  return iVar1;
}
