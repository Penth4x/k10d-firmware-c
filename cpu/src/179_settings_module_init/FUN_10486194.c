/* @k10d FUN_10486194 @ 0x10486194
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 179_settings_module_init (address-natural: after chain_two_helper_calls_10486176 0x10486176)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10486194(int param_1)

{
  *(uint8_t *)(param_1 + 0x50) = 1;
  return;
}
