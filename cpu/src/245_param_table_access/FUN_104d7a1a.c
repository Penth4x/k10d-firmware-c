/* @k10d FUN_104d7a1a @ 0x104d7a1a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 245_param_table_access (address-natural: after forward_two_params_to_helper_104d79f0 0x104d79f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d7a1a(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x108) = param_2;
  return;
}
