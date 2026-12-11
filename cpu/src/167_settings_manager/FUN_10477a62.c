/* @k10d FUN_10477a62 @ 0x10477a62
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 72 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_1047796e 0x1047796e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10477a62(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = 0;
  iVar4 = 0x1a;
  do {
    iVar5 = iVar4;
    iVar1 = param_1 + 0x1e;
    *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + param_1);
    iVar3 = iVar2 + 2;
    *(uint8_t *)(iVar2 + 1 + iVar1) = *(uint8_t *)(iVar2 + 1 + param_1);
    iVar2 = iVar2 + 3;
    iVar4 = iVar5 + -3;
    *(uint8_t *)(iVar3 + iVar1) = *(uint8_t *)(iVar3 + param_1);
  } while (-1 < iVar4);
  iVar5 = iVar5 + -1;
  do {
    *(uint8_t *)(iVar2 + param_1 + 0x1e) = *(uint8_t *)(iVar2 + param_1);
    iVar5 = iVar5 + -1;
    iVar2 = iVar2 + 1;
  } while (-1 < iVar5);
  *(uint8_t *)(param_1 + 0x1e + iVar2) = 0;
  return param_1 + 0x1e;
}
