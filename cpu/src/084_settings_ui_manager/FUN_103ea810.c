/* @k10d FUN_103ea810 @ 0x103ea810
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 084_settings_ui_manager (address-natural: after get_setting_based_index_value 0x103ea7a6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103ea810(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x48;
  return 0x48;
}
