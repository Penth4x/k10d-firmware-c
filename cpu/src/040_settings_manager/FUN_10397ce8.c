/* @k10d FUN_10397ce8 @ 0x10397ce8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after set_flag_and_update_two_fields_10397ca6 0x10397ca6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_10397ce8(int param_1)

{
  return *(uint8_t *)(param_1 + 0x6e);
}
