/* @k10d FUN_103cb92e @ 0x103cb92e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 062_settings_menu_ui (address-natural: after register_menu_items_by_type_103cb776 0x103cb776)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103cb92e(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0;
  if (*(int *)(param_1 + 0x18) == 0x1050071) {
    *(uint8_t *)(param_1 + 0x21) = 9;
  }
  else if (*(int *)(param_1 + 0x18) == 0x1050010) {
    *(uint8_t *)(param_1 + 0x21) = 10;
  }
  return *(uint8_t *)(param_1 + 0x21);
}
