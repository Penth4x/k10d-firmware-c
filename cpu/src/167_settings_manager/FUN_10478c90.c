/* @k10d FUN_10478c90 @ 0x10478c90
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 167_settings_manager (address-natural: after check_division_result_within_limit 0x10478bb6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10478c90(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  for (iVar2 = *(int *)(param_1 + 0xea4c); iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x38)) {
    iVar1 = (uint)*(ushort *)(iVar2 + 4) + iVar1;
  }
  return iVar1;
}
