/* @k10d FUN_10409302 @ 0x10409302
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 091_settings_menu_ui (address-natural: after store_setting_value_by_id 0x104092ae)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10409302(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 99;
  return 99;
}
