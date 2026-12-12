/* @k10d FUN_103da978 @ 0x103da978
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 079_settings_menu_ui (address-natural: after get_mode_specific_setting_id_103da8f8 0x103da8f8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103da978(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x49;
  return 0x49;
}
