/* @k10d FUN_103dfdce @ 0x103dfdce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 081_settings_ui_manager (address-natural: after get_setting_value_by_mode_103dfd64 0x103dfd64)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103dfdce(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x43;
  return 0x43;
}
