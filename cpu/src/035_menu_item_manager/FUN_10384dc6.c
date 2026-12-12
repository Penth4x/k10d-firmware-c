/* @k10d FUN_10384dc6 @ 0x10384dc6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 035_menu_item_manager (address-natural: after build_two_menu_lists 0x10384ce4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10384dc6(int param_1,int param_2)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x74 + param_2) == '\0') {
    iVar1 = 0x30d0072;
  }
  else {
    iVar1 = 0x30d0022;
  }
  return iVar1 + param_2;
}
