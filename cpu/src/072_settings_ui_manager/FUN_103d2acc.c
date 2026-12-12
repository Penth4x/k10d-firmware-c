/* @k10d FUN_103d2acc @ 0x103d2acc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 072_settings_ui_manager (address-natural: after send_pair_of_object_commands 0x103d28fe)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103d2acc(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}
