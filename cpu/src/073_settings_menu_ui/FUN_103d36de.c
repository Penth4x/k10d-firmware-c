/* @k10d FUN_103d36de @ 0x103d36de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 073_settings_menu_ui (address-natural: after get_setting_value_by_mode_103d3674 0x103d3674)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d36de(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x5e;
  return 0x5e;
}
