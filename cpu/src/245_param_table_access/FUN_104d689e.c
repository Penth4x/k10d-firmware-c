/* @k10d FUN_104d689e @ 0x104d689e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 245_param_table_access (address-natural: after write_field_at_offset_0x2370 0x104d6896)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104d689e(int param_1)

{
  return *(uint32_t *)(param_1 + 0x2370);
}
