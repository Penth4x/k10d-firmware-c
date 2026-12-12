/* @k10d FUN_103dafe4 @ 0x103dafe4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 079_settings_menu_ui (address-natural: after get_setting_mode_value_103daf7a 0x103daf7a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103dafe4(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x53;
  return 0x53;
}
