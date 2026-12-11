/* @k10d FUN_104d7118 @ 0x104d7118
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 245_param_table_access (address-natural: after read_first_word_104d70e8 0x104d70e8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104d7118(int param_1)

{
  return *(uint8_t *)(param_1 + 0x10);
}
