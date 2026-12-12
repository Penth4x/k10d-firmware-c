/* @k10d FUN_10378078 @ 0x10378078
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 035_menu_item_manager (address-natural: after store_param_and_call_two_helpers_10378024 0x10378024)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10378078(int param_1,int param_2)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x34 + param_2) == '\0') {
    iVar1 = 0x300001e;
  }
  else {
    iVar1 = 0x300000a;
  }
  return iVar1 + param_2;
}
