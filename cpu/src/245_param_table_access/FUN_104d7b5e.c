/* @k10d FUN_104d7b5e @ 0x104d7b5e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 245_param_table_access (address-natural: after forward_two_args_to_helper_104d7af0 0x104d7af0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104d7b5e(int param_1)

{
  return *(uint8_t *)(param_1 + 0x117);
}
