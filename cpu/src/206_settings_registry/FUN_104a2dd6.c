/* @k10d FUN_104a2dd6 @ 0x104a2dd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 206_settings_registry (address-natural: after invoke_two_virtual_methods_104a2d92 0x104a2d92)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104a2dd6(int param_1,int param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x24 + param_2 * 4) = param_3;
  return 1;
}
