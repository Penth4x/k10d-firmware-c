/* @k10d FUN_1047e50c @ 0x1047e50c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 170_settings_manager (address-natural: after decrement_and_call_helper 0x1047e4a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1047e50c(int *param_1,int param_2,uint8_t param_3)

{
  uint32_t uVar1;
  
  if ((param_2 < 0) || (param_1[1] <= param_2)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
    *(uint8_t *)(*param_1 + param_2) = param_3;
  }
  return uVar1;
}
