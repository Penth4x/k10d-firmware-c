/* @k10d FUN_10526ff0 @ 0x10526ff0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 242 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526f6e 0x10526f6e)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_10526ff0(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  uVar2 = 0;
  iVar4 = 3;
  iVar1 = 0;
  iVar3 = param_1 + 8;
  do {
    iVar5 = param_1 + 0x108;
    if (param_2 == *(int *)(iVar5 + iVar1 + 0xc)) {
      uVar2 = *(int *)(iVar5 + iVar1 + 8) * *(int *)(iVar3 + iVar1 + 0xc) + uVar2;
    }
    iVar6 = iVar5 + iVar1 + 0x10;
    if (param_2 == *(int *)(iVar6 + 0xc)) {
      uVar2 = *(int *)(iVar6 + 8) * *(int *)(iVar3 + iVar1 + 0x10 + 0xc) + uVar2;
    }
    iVar6 = iVar5 + iVar1 + 0x20;
    if (param_2 == *(int *)(iVar6 + 0xc)) {
      uVar2 = *(int *)(iVar6 + 8) * *(int *)(iVar3 + iVar1 + 0x20 + 0xc) + uVar2;
    }
    iVar5 = iVar5 + iVar1 + 0x30;
    if (param_2 == *(int *)(iVar5 + 0xc)) {
      uVar2 = *(int *)(iVar5 + 8) * *(int *)(iVar3 + iVar1 + 0x30 + 0xc) + uVar2;
    }
    iVar4 = iVar4 + -1;
    iVar1 = iVar1 + 0x40;
  } while (-1 < iVar4);
  return uVar2 / (*(volatile uint32_t *)0x105f931c);
}
