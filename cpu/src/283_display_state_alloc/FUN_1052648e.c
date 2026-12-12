/* @k10d FUN_1052648e @ 0x1052648e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_1052648e(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar1 = 0;
  iVar6 = 3;
  iVar4 = 0;
  iVar3 = 0;
  iVar2 = 0;
  iVar5 = 0;
  do {
    iVar7 = param_1 + 8;
    iVar1 = *(int *)(iVar7 + iVar4 + 0xc) + iVar1;
    iVar3 = *(int *)(iVar7 + iVar4 + 0x1c) + iVar3;
    iVar2 = *(int *)(iVar7 + iVar4 + 0x2c) + iVar2;
    iVar5 = *(int *)(iVar7 + iVar4 + 0x3c) + iVar5;
    iVar4 = iVar4 + 0x40;
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  return iVar2 + iVar5 + iVar1 + iVar3;
}
