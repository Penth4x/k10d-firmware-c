/* @k10d FUN_104d6dbc @ 0x104d6dbc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 245_param_table_access (address-natural: after store_value_at_offset_0x2b14 0x104d6db4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104d6dbc(int param_1)

{
  return *(uint32_t *)(param_1 + 0x2b14);
}
