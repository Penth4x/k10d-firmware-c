/* @k10d FUN_103e7cc0 @ 0x103e7cc0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 083_settings_menu_ui (address-natural: after get_setting_mode_value_103e7c56 0x103e7c56)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103e7cc0(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x46;
  return 0x46;
}
