/* @k10d FUN_104d5454 @ 0x104d5454
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 245_param_table_access (address-natural: after read_array_element_104d544c 0x104d544c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d5454(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x14) = param_2;
  return;
}
