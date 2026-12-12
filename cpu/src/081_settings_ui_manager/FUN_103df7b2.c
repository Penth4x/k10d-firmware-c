/* @k10d FUN_103df7b2 @ 0x103df7b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 081_settings_ui_manager (address-natural: after get_setting_mode_value_103df748 0x103df748)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103df7b2(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x5b;
  return 0x5b;
}
