/* @k10d FUN_1046043e @ 0x1046043e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 136_menu_field_manager (address-natural: after test_field_bit_or_nonzero 0x104603b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_1046043e(int param_1,int param_2,byte param_3)

{
  return (*(byte *)(param_1 + 4 + param_2) & param_3) != 0;
}
