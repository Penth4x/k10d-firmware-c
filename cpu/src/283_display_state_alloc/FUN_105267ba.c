/* @k10d FUN_105267ba @ 0x105267ba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 440 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x10526970) overlaps instruction at (ram,0x1052696e)
    */

int FUN_105267ba(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar2 = 0;
  iVar6 = 3;
  iVar1 = 0;
  iVar4 = 0;
  iVar3 = 0;
  iVar5 = 0;
  do {
    iVar8 = param_1 + 0x108;
    iVar7 = param_1 + 8;
    iVar2 = (*(int *)(iVar8 + iVar1 + 8) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar7 + iVar1) + iVar2;
    iVar4 = (*(int *)(iVar8 + iVar1 + 0x10 + 8) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar7 + iVar1 + 0x10) +
            iVar4;
    iVar3 = (*(int *)(iVar8 + iVar1 + 0x20 + 8) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar7 + iVar1 + 0x20) +
            iVar3;
    iVar5 = (*(int *)(iVar8 + iVar1 + 0x30 + 8) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar7 + iVar1 + 0x30) +
            iVar5;
    iVar1 = iVar1 + 0x40;
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  return iVar3 + iVar5 + iVar2 + iVar4;
}
