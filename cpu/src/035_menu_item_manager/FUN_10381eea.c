/* @k10d FUN_10381eea @ 0x10381eea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 035_menu_item_manager (address-natural: after write_word_and_notify 0x10381e64)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10381eea(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = 0;
  iVar4 = 1;
  iVar1 = param_2 * 9;
  do {
    iVar3 = param_1 + 0x6c;
    *(uint8_t *)(iVar3 + iVar1) = *(uint8_t *)(param_3 + iVar2);
    *(uint8_t *)(iVar3 + iVar1 + 1) = *(uint8_t *)(param_3 + iVar2 + 1);
    *(uint8_t *)(iVar3 + iVar1 + 2) = *(uint8_t *)(param_3 + iVar2 + 2);
    *(uint8_t *)(iVar3 + iVar1 + 3) = *(uint8_t *)(param_3 + iVar2 + 3);
    iVar2 = iVar2 + 4;
    iVar4 = iVar4 + -1;
    iVar1 = iVar1 + 4;
  } while (-1 < iVar4);
  *(uint8_t *)(param_1 + 0x6c + param_2 * 9 + iVar2) = 0;
  return;
}
