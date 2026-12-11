/* @k10d FUN_104e4b8e @ 0x104e4b8e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after iterate_object_array_virtual 0x104e4ac4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_104e4b8e(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x40) + (param_2 + -100) * 4);
  iVar1 = 0;
  if (iVar2 != 0) {
    for (iVar2 = *(int *)(iVar2 + 0x1c); iVar2 != 0; iVar2 = *(int *)(iVar2 + 0xc)) {
      iVar1 = iVar1 + 1;
    }
  }
  return iVar1;
}
