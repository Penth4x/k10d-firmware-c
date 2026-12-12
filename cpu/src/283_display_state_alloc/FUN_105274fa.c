/* @k10d FUN_105274fa @ 0x105274fa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 264 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_105270e2 0x105270e2)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x10527818) overlaps instruction at (ram,0x10527816)
    */

int FUN_105274fa(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = 0;
  iVar5 = 3;
  iVar1 = 0;
  iVar4 = param_1 + 8;
  while( true ) {
    iVar6 = param_1 + 0x108;
    piVar3 = (int *)(iVar6 + iVar1);
    if (param_2 == piVar3[3]) {
      iVar2 = (((piVar3[2] * *piVar3) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar4 + iVar1 + 8)) / (*(volatile uint32_t *)0x105f931c)
              + iVar2;
    }
    piVar3 = (int *)(iVar6 + iVar1 + 0x10);
    if (param_2 == piVar3[3]) {
      iVar2 = (((piVar3[2] * *piVar3) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar4 + iVar1 + 0x10 + 8)) /
              (*(volatile uint32_t *)0x105f931c) + iVar2;
    }
    piVar3 = (int *)(iVar6 + iVar1 + 0x20);
    if (param_2 == piVar3[3]) {
      iVar2 = (((piVar3[2] * *piVar3) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar4 + iVar1 + 0x20 + 8)) /
              (*(volatile uint32_t *)0x105f931c) + iVar2;
    }
    piVar3 = (int *)(iVar6 + iVar1 + 0x30);
    if (param_2 == piVar3[3]) {
      iVar2 = (((piVar3[2] * *piVar3) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar4 + iVar1 + 0x30 + 8)) /
              (*(volatile uint32_t *)0x105f931c) + iVar2;
    }
    iVar5 = iVar5 + -1;
    if (iVar5 < 0) break;
    iVar1 = iVar1 + 0x40;
  }
  return iVar2;
}
