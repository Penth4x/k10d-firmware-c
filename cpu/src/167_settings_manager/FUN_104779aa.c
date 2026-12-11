/* @k10d FUN_104779aa @ 0x104779aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 60 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_1047796e 0x1047796e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_104779aa(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = 0;
  iVar4 = 3;
  do {
    iVar3 = param_1 + 0x1e;
    *(uint8_t *)(iVar1 + iVar3) = *(uint8_t *)(iVar1 + param_1);
    *(uint8_t *)(iVar1 + 1 + iVar3) = *(uint8_t *)(iVar1 + 1 + param_1);
    iVar2 = iVar1 + 3;
    *(uint8_t *)(iVar1 + 2 + iVar3) = *(uint8_t *)(iVar1 + 2 + param_1);
    iVar1 = iVar1 + 4;
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar2 + iVar3) = *(uint8_t *)(iVar2 + param_1);
  } while (-1 < iVar4);
  *(uint8_t *)(param_1 + 0x1e + iVar1) = 0;
  return param_1 + 0x1e;
}
