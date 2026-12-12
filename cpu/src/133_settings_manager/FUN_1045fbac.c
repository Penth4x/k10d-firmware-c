/* @k10d FUN_1045fbac @ 0x1045fbac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 133_settings_manager (address-natural: after read_pair_from_object 0x1045fb20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
byte FUN_1045fbac(int param_1,int param_2,byte param_3)

{
  return *(byte *)(param_1 + 4 + param_2) & param_3;
}
