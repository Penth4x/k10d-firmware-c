/* @k10d FUN_104d5c7c @ 0x104d5c7c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 245_param_table_access (address-natural: after read_word_from_array_104d5c74 0x104d5c74)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d5c7c(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x14) = param_2;
  return;
}
