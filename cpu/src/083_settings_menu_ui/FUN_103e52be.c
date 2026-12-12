/* @k10d FUN_103e52be @ 0x103e52be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 083_settings_menu_ui (address-natural: after get_setting_sub_id_by_index 0x103e5206)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103e52be(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}
