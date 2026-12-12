/* @k10d FUN_103e0e9a @ 0x103e0e9a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 081_settings_ui_manager (address-natural: after get_setting_index_by_id_103e0e14 0x103e0e14)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103e0e9a(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}
