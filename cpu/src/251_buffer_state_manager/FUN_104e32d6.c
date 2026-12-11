/* @k10d FUN_104e32d6 @ 0x104e32d6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 251_buffer_state_manager (address-natural: after lookup_table_entry_by_index_104e31de 0x104e31de)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_104e32d6(int param_1,int param_2)

{
  if (param_2 != 0) {
    *(int *)(param_1 + 0xc4) = param_2;
  }
  return param_2 != 0;
}
