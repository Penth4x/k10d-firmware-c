/* @k10d FUN_103da982 @ 0x103da982
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 079_settings_menu_ui (address-natural: after get_mode_specific_setting_id_103da8f8 0x103da8f8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103da982(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}
