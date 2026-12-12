/* @k10d FUN_10386352 @ 0x10386352
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 035_menu_item_manager (address-natural: after build_menu_item_groups 0x10386270)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10386352(int param_1,int param_2)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x44 + param_2) == '\0') {
    iVar1 = 0x30b001e;
  }
  else {
    iVar1 = 0x30b000a;
  }
  return iVar1 + param_2;
}
