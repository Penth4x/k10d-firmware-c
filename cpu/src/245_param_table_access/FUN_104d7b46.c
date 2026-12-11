/* @k10d FUN_104d7b46 @ 0x104d7b46
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 245_param_table_access (address-natural: after forward_two_args_to_helper_104d7af0 0x104d7af0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d7b46(int param_1,uint32_t *param_2,uint32_t *param_3)

{
  *param_2 = *(uint32_t *)(param_1 + 0x108);
  *param_3 = *(uint32_t *)(param_1 + 0x10c);
  return;
}
