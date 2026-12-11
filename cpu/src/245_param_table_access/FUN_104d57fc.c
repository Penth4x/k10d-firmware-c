/* @k10d FUN_104d57fc @ 0x104d57fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 245_param_table_access (address-natural: after read_word_from_array_104d57f4 0x104d57f4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d57fc(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x9c) = param_2;
  return;
}
