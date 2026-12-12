/* @k10d FUN_1038631a @ 0x1038631a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 56 bytes)
 * unit: 035_menu_item_manager (address-natural: after build_menu_item_groups 0x10386270)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_1038631a(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  if (0 < *(int *)(param_1 + 0x6c)) {
    iVar2 = 0x30b000a;
    iVar3 = 0x30b001e;
    do {
      if ((param_2 == iVar2) || (param_2 == iVar3)) {
        return iVar1 + 1;
      }
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 1;
    } while (iVar1 < *(int *)(param_1 + 0x6c));
  }
  return 0;
}
