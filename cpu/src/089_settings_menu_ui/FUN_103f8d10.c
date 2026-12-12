/* @k10d FUN_103f8d10 @ 0x103f8d10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 089_settings_menu_ui (address-natural: after register_menu_item_and_update_ev 0x103f8ad8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103f8d10(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x38;
  return 0x38;
}
