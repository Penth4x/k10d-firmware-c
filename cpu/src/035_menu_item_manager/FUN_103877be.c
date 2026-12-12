/* @k10d FUN_103877be @ 0x103877be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 035_menu_item_manager (address-natural: after build_menu_item_list_103876dc 0x103876dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_103877be(int param_1,int param_2)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x58 + param_2) == '\0') {
    iVar1 = 0x30c0041;
  }
  else {
    iVar1 = 0x30c0014;
  }
  return iVar1 + param_2;
}
