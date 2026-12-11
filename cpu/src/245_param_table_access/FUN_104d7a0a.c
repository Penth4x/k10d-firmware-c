/* @k10d FUN_104d7a0a @ 0x104d7a0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 245_param_table_access (address-natural: after forward_two_params_to_helper_104d79f0 0x104d79f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d7a0a(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x104) = param_2;
  return;
}
