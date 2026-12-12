/* @k10d FUN_103cd51a @ 0x103cd51a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 065_settings_ui_manager (address-natural: after get_setting_index_by_mode_103cd49a 0x103cd49a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103cd51a(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x47;
  return 0x47;
}
