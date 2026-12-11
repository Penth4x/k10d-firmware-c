/* @k10d FUN_10516a20 @ 0x10516a20
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 274_ae_param_manager (address-natural: after remove_entry_from_array_105169e8 0x105169e8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10516a20(int param_1)

{
  return *(uint32_t *)(param_1 + 0x7c);
}
