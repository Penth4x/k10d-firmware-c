/* @k10d cpucom_cam_cmd_0xa4 @ 0x10463094
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 139_cpucom_dispatch (address-natural: after cpucom_cam_cmd_0xa3 0x1046307c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void cpucom_cam_cmd_0xa4(int *param_1,uint32_t param_2)

{
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  cpucom_cam_send_cmd(param_1,param_1 + 1,0x24,(void *)((int)&uStack_4 + 3),0);
  return;
}
