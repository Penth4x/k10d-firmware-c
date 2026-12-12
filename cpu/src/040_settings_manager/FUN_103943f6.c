/* @k10d FUN_103943f6 @ 0x103943f6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 040_settings_manager (address-natural: after poll_until_flag_clear_10394370 0x10394370)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103943f6(int param_1)

{
  *(uint8_t *)(param_1 + 0x4d) = 1;
  return;
}
