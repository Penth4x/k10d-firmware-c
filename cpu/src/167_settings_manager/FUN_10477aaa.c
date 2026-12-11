/* @k10d FUN_10477aaa @ 0x10477aaa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 78 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_1047796e 0x1047796e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10477aaa(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = 0;
  iVar4 = 2;
  iVar1 = 0x11;
  do {
    iVar3 = param_1 + 0x1e;
    *(uint8_t *)(iVar3 + iVar2) = *(uint8_t *)(param_1 + iVar1);
    *(uint8_t *)(iVar3 + iVar2 + 1) = *(uint8_t *)(param_1 + iVar1 + 1);
    *(uint8_t *)(iVar3 + iVar2 + 2) = *(uint8_t *)(param_1 + iVar1 + 2);
    *(uint8_t *)(iVar3 + iVar2 + 3) = *(uint8_t *)(param_1 + iVar1 + 3);
    iVar2 = iVar2 + 4;
    iVar4 = iVar4 + -1;
    iVar1 = iVar1 + 4;
  } while (-1 < iVar4);
  *(uint8_t *)(param_1 + 0x1e + iVar2) = 0;
  return param_1 + 0x1e;
}
