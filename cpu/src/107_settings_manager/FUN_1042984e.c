/* @k10d FUN_1042984e @ 0x1042984e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 74 bytes)
 * unit: 107_settings_manager (address-natural: after copy_structured_data_blocks 0x10429506)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1042984e(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = param_3 * 0x80 + 0x128;
  iVar2 = 0x1f;
  iVar1 = 0;
  do {
    iVar4 = param_1 + 0x98;
    *(uint *)(param_2 + iVar1) = (uint)*(byte *)(iVar4 + iVar3);
    *(uint *)(param_2 + iVar1 + 4) = (uint)*(byte *)(iVar4 + iVar3 + 1);
    *(uint *)(param_2 + iVar1 + 8) = (uint)*(byte *)(iVar4 + iVar3 + 2);
    *(uint *)(param_2 + iVar1 + 0xc) = (uint)*(byte *)(iVar4 + iVar3 + 3);
    iVar1 = iVar1 + 0x10;
    iVar2 = iVar2 + -1;
    iVar3 = iVar3 + 4;
  } while (-1 < iVar2);
  return 0x80;
}
