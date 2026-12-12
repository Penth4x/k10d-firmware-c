/* @k10d FUN_103e6f2e @ 0x103e6f2e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 083_settings_menu_ui (address-natural: after apply_setting_change 0x103e6e5e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103e6f2e(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x2f;
  return 0x2f;
}
