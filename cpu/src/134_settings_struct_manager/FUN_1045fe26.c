/* @k10d FUN_1045fe26 @ 0x1045fe26
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 134_settings_struct_manager (address-natural: after FUN_1045fe1e 0x1045fe1e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_1045fe26(int param_1,int param_2)

{
  return *(char *)(param_1 + 4 + param_2) != '\0';
}
