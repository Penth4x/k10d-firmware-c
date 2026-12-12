/* @k10d FUN_105264e8 @ 0x105264e8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 64 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_105264e8(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  
  iVar1 = 0;
  iVar6 = 3;
  iVar2 = 0;
  param_1 = param_1 + 8;
  do {
    piVar7 = (int *)(param_1 + iVar2);
    iVar3 = iVar2 + 0x10;
    iVar4 = iVar2 + 0x20;
    iVar5 = iVar2 + 0x30;
    iVar2 = iVar2 + 0x40;
    iVar1 = *piVar7 + iVar1 + *(int *)(param_1 + iVar3) + *(int *)(param_1 + iVar4) +
            *(int *)(param_1 + iVar5);
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  return iVar1;
}
