/* @k10d FUN_103e3d1c @ 0x103e3d1c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 082_settings_menu_ui (address-natural: after get_setting_mode_value_103e3cb2 0x103e3cb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103e3d1c(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x59;
  return 0x59;
}
