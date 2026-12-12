/* @k10d FUN_103c2e08 @ 0x103c2e08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 056_settings_ui_manager (address-natural: after get_setting_option_pointer 0x103c2b0a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103c2e08(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}
