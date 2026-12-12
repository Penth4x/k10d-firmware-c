/* @k10d FUN_103d7b08 @ 0x103d7b08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 077_settings_menu_ui (address-natural: after get_setting_index_by_mode_103d7a9e 0x103d7a9e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d7b08(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x41;
  return 0x41;
}
