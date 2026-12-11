/* @k10d FUN_10399818 @ 0x10399818
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 58 bytes)
 * unit: 040_settings_manager (address-natural: after call_helper_four_times_rotating_params 0x1039979a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10399818(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = *(int *)(param_1 + 0x28);
  if (iVar1 == 0) {
    uVar2 = 0x5060014;
  }
  else if (iVar1 == 1) {
    uVar2 = 0x5060016;
  }
  else if (iVar1 == 2) {
    uVar2 = 0x5060018;
  }
  else if (iVar1 == 3) {
    uVar2 = 0x506001a;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
