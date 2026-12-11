/* @k10d FUN_10477f54 @ 0x10477f54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 167_settings_manager (address-natural: after call_helper_with_field_0x1c 0x10477f42)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10477f54(int param_1)

{
  uint32_t uVar1;
  
  if ((*(int *)(param_1 + 0x6c) == 0) && (*(int *)(param_1 + 0x70) == 0)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}
