/* @k10d FUN_103760b4 @ 0x103760b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 035_menu_item_manager (address-natural: after store_param_and_call_two_helpers_10376060 0x10376060)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_103760b4(int param_1,int param_2)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x34 + param_2) == '\0') {
    iVar1 = 0x3020072;
  }
  else {
    iVar1 = 0x3020022;
  }
  return iVar1 + param_2;
}
