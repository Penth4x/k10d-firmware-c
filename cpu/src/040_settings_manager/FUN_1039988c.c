/* @k10d FUN_1039988c @ 0x1039988c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 040_settings_manager (address-natural: after call_helper_four_times_rotating_params 0x1039979a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1039988c(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = *(int *)(param_1 + 0x30);
  if (iVar1 == 0) {
    uVar2 = 0x5060032;
  }
  else if (iVar1 == 1) {
    uVar2 = 0x5060034;
  }
  else if (iVar1 == 2) {
    uVar2 = 0x5060036;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
