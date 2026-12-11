/* @k10d FUN_10526df0 @ 0x10526df0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 130 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10526df0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = 0;
  iVar5 = 3;
  iVar3 = 0;
  iVar2 = param_1 + 8;
  do {
    iVar4 = param_1 + 0x108;
    if (param_2 == *(int *)(iVar4 + iVar3 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0xc) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x10 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x10 + 0xc) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x20 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x20 + 0xc) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x30 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x30 + 0xc) + iVar1;
    }
    iVar5 = iVar5 + -1;
    iVar3 = iVar3 + 0x40;
  } while (-1 < iVar5);
  return iVar1;
}
