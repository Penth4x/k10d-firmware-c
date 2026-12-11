/* @k10d FUN_10382052 @ 0x10382052
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 035_menu_item_manager (address-natural: after set_index_and_dispatch_event 0x10381fc0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10382052(int param_1,int param_2)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0xa2 + param_2) == '\0') {
    iVar1 = 0x3080038;
  }
  else {
    iVar1 = 0x308001a;
  }
  return iVar1 + param_2;
}
