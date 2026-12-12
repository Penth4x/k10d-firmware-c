/* @k10d FUN_1039099e @ 0x1039099e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 037_sr_settings_handler (address-natural: after forward_two_params_to_helper_10390990 0x10390990)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_1039099e(int param_1)

{
  return *(uint8_t *)(param_1 + 0x5c);
}
