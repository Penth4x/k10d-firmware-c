/* @k10d FUN_104d5c82 @ 0x104d5c82
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 245_param_table_access (address-natural: after read_word_from_array_104d5c74 0x104d5c74)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104d5c82(int param_1)

{
  return *(uint32_t *)(param_1 + 0x14);
}
