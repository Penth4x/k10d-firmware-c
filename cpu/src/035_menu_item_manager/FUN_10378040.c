/* @k10d FUN_10378040 @ 0x10378040
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 56 bytes)
 * unit: 035_menu_item_manager (address-natural: after store_param_and_call_two_helpers_10378024 0x10378024)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10378040(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  if (0 < *(int *)(param_1 + 0x5c)) {
    iVar2 = 0x300000a;
    iVar3 = 0x300001e;
    do {
      if ((param_2 == iVar2) || (param_2 == iVar3)) {
        return iVar1 + 1;
      }
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 1;
    } while (iVar1 < *(int *)(param_1 + 0x5c));
  }
  return 0;
}
