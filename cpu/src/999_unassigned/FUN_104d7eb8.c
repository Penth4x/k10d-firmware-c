/* @k10d FUN_104d7eb8 @ 0x104d7eb8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 999_unassigned (address-natural: after store_value_at_offset_0x20_104d7eb2 0x104d7eb2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104d7eb8(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = 0;
  do {
    if (param_2 == *(int *)(param_1 + iVar1)) {
      *(int *)(param_1 + 0x20) = iVar2;
      return 1;
    }
    iVar1 = iVar1 + 4;
    iVar2 = iVar2 + 1;
  } while (iVar1 < 0x20);
  return 0;
}
