/* @k10d FUN_10460bee @ 0x10460bee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 137_settings_manager (address-natural: after FUN_10460bb2 0x10460bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10460bee(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 5;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + param_1 + 4);
  } while (iVar1 != 0);
  return;
}
