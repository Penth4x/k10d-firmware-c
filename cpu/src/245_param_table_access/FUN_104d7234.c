/* @k10d FUN_104d7234 @ 0x104d7234
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 245_param_table_access (address-natural: after call_helper_and_store_result_104d71d6 0x104d71d6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104d7234(int param_1)

{
  return *(uint8_t *)(param_1 + 0x18);
}
