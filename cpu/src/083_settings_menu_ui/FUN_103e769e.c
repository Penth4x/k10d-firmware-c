/* @k10d FUN_103e769e @ 0x103e769e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 083_settings_menu_ui (address-natural: after get_setting_mode_value_103e763a 0x103e763a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103e769e(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  return;
}
