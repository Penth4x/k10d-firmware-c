/* @k10d FUN_1039bd74 @ 0x1039bd74
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after set_field_and_call_helper_1039bd48 0x1039bd48)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_1039bd74(int param_1)

{
  return *(uint16_t *)(param_1 + 100);
}
