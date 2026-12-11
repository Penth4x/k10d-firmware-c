/* @k10d FUN_104d722e @ 0x104d722e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 245_param_table_access (address-natural: after call_helper_and_store_result_104d71d6 0x104d71d6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d722e(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x18) = param_2;
  return;
}
