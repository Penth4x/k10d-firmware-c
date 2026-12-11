/* @k10d FUN_1039b790 @ 0x1039b790
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after select_one_of_four_slots_1039b712 0x1039b712)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1039b790(int param_1)

{
  return *(uint32_t *)(param_1 + 0x40);
}
