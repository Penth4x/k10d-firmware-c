/* @k10d call_helper_with_fixed_args_104630b2 @ 0x104630b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 139_cpucom_dispatch (address-natural: after call_init_with_offset_and_size 0x10463096)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int call_helper_with_fixed_args_104630b2(int *param_1,uint32_t param_2)

{
  uintptr_t sp;
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  return issue_indexed_command_and_wait(param_1,param_1 + 1,0x25,(void *)((int)&uStack_4 + 3),0);
}
