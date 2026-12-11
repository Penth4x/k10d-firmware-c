/* @k10d FUN_1052fd72 @ 0x1052fd72
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 134 bytes)
 * unit: 290_display_settings_init (address-natural: after init_four_sram_structs 0x1052fc84)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1052fd72(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = 0;
  uVar2 = 0;
  iVar1 = param_2 * 4;
  do {
    uVar2 = uVar2 + 1 & 0xffff;
    iVar4 = uVar3 * 2;
    uVar3 = uVar3 + 1 & 0xffff;
    *(uint16_t *)(param_3 + iVar4) =
         *(uint16_t *)(*(int *)(*(int *)(param_1 + 0x14) + iVar1) + uVar2 * 2);
  } while (uVar3 < 0x100);
  uVar2 = 0x100;
  do {
    iVar4 = uVar2 * 2;
    uVar2 = uVar2 + 1 & 0xffff;
    *(uint16_t *)(param_3 + iVar4) =
         *(uint16_t *)(*(int *)(*(int *)(param_1 + 0x14) + iVar1) + 0x1fe);
  } while (uVar2 < 0x400);
  uVar2 = 0x400;
  uVar3 = 0;
  do {
    uVar3 = uVar3 + 1 & 0xffff;
    iVar4 = uVar2 * 2;
    uVar2 = uVar2 + 1 & 0xffff;
    *(uint16_t *)(param_3 + iVar4) =
         *(uint16_t *)(*(int *)(*(int *)(param_1 + 0x18) + iVar1) + uVar3 * 2);
  } while (uVar2 < 0x500);
  uVar2 = 0x500;
  do {
    iVar1 = uVar2 * 2;
    uVar2 = uVar2 + 1 & 0xffff;
    *(uint16_t *)(param_3 + iVar1) =
         *(uint16_t *)(*(int *)(*(int *)(param_1 + 0x18) + param_2 * 4) + 0x1fe);
  } while (uVar2 < 0x800);
  return 0;
}
