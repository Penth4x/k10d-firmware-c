/* @k10d FUN_10478c52 @ 0x10478c52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 167_settings_manager (address-natural: after check_division_result_within_limit 0x10478bb6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10478c52(int param_1)

{
  return *(uint32_t *)(param_1 + 0xea44);
}
