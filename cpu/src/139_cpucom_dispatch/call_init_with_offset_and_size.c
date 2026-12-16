/* @k10d call_init_with_offset_and_size @ 0x10463094
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 139_cpucom_dispatch (address-natural: after call_helper_with_offset_and_zero_1046307c 0x1046307c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void call_init_with_offset_and_size(int *param_1,uint32_t param_2)

{
  uintptr_t sp;
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  issue_indexed_command_and_wait(param_1,param_1 + 1,0x24,(void *)((int)&uStack_4 + 3),0);
  return;
}
