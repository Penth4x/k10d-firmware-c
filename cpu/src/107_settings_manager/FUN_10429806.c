/* @k10d FUN_10429806 @ 0x10429806
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 72 bytes)
 * unit: 107_settings_manager (address-natural: after copy_structured_data_blocks 0x10429506)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10429806(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = param_3 * 0x80 + 0x128;
  iVar3 = 0x1f;
  iVar1 = 0;
  do {
    iVar2 = param_1 + 0x98;
    *(char *)(iVar2 + iVar4) = (char)*(uint32_t *)(param_2 + iVar1);
    *(char *)(iVar2 + iVar4 + 1) = (char)*(uint32_t *)(param_2 + iVar1 + 4);
    *(char *)(iVar2 + iVar4 + 2) = (char)*(uint32_t *)(param_2 + iVar1 + 8);
    *(char *)(iVar2 + iVar4 + 3) = (char)*(uint32_t *)(param_2 + iVar1 + 0xc);
    iVar1 = iVar1 + 0x10;
    iVar3 = iVar3 + -1;
    iVar4 = iVar4 + 4;
  } while (-1 < iVar3);
  return;
}
