/* @k10d FUN_1037a666 @ 0x1037a666
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 035_menu_item_manager (address-natural: after store_value_and_call_two_helpers 0x1037a612)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_1037a666(int param_1,int param_2)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x34 + param_2) == '\0') {
    iVar1 = 0x3010041;
  }
  else {
    iVar1 = 0x3010014;
  }
  return iVar1 + param_2;
}
