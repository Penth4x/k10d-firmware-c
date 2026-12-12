/* @k10d FUN_103e61a6 @ 0x103e61a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 083_settings_menu_ui (address-natural: after get_mode_specific_setting_id_103e6110 0x103e6110)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103e61a6(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x52;
  return 0x52;
}
