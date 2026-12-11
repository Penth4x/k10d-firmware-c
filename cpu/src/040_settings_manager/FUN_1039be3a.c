/* @k10d FUN_1039be3a @ 0x1039be3a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after set_flag_and_update_two_fields_1039bdf8 0x1039bdf8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_1039be3a(int param_1)

{
  return *(uint8_t *)(param_1 + 0x66);
}
