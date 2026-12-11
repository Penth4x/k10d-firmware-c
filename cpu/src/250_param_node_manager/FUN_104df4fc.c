/* @k10d FUN_104df4fc @ 0x104df4fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 250_param_node_manager (address-natural: after release_heap_block_and_clear_104df4d2 0x104df4d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_104df4fc(int *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = param_1[1];
  iVar1 = 0;
  if (uVar4 != 0) {
    uVar3 = 0;
    if (uVar4 != 0) {
      iVar2 = 0;
      do {
        uVar3 = uVar3 + 1;
        iVar1 = (uint)*(ushort *)(*param_1 + iVar2 + 4) + iVar1;
        iVar2 = iVar2 + 0x3c;
      } while (uVar3 < uVar4);
    }
  }
  return iVar1;
}
