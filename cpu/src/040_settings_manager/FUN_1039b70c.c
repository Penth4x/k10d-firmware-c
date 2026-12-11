/* @k10d FUN_1039b70c @ 0x1039b70c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after select_one_of_four_slots_1039b68e 0x1039b68e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1039b70c(int param_1)

{
  return *(uint32_t *)(param_1 + 0x3c);
}
