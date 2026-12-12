/* @k10d FUN_105265dc @ 0x105265dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 478 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_105265dc(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iStack_8;
  
  iVar2 = 0;
  iStack_8 = 3;
  iVar1 = 0;
  iVar3 = 0;
  iVar4 = 0;
  iVar7 = 0;
  do {
    iVar6 = param_1 + 0x108;
    iVar5 = param_1 + 8;
    iVar2 = (*(int *)(iVar6 + iVar1 + 8) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar5 + iVar1 + 0xc) + iVar2;
    iVar3 = (*(int *)(iVar6 + iVar1 + 0x10 + 8) / (*(volatile uint32_t *)0x105f931c)) *
            *(int *)(iVar5 + iVar1 + 0x10 + 0xc) + iVar3;
    iVar4 = (*(int *)(iVar6 + iVar1 + 0x20 + 8) / (*(volatile uint32_t *)0x105f931c)) *
            *(int *)(iVar5 + iVar1 + 0x20 + 0xc) + iVar4;
    iVar7 = (*(int *)(iVar6 + iVar1 + 0x30 + 8) / (*(volatile uint32_t *)0x105f931c)) *
            *(int *)(iVar5 + iVar1 + 0x30 + 0xc) + iVar7;
    iVar1 = iVar1 + 0x40;
    iStack_8 = iStack_8 + -1;
  } while (-1 < iStack_8);
  return iVar4 + iVar7 + iVar2 + iVar3;
}
