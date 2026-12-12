/* @k10d FUN_103e59d0 @ 0x103e59d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 083_settings_menu_ui (address-natural: after get_setting_mode_value_103e595c 0x103e595c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103e59d0(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}
