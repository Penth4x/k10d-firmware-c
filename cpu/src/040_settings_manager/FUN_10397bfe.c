/* @k10d FUN_10397bfe @ 0x10397bfe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after set_field_and_call_helper_10397bd2 0x10397bd2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_10397bfe(int param_1)

{
  return *(uint16_t *)(param_1 + 0x68);
}
