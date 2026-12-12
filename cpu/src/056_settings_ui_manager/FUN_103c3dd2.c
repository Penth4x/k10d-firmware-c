/* @k10d FUN_103c3dd2 @ 0x103c3dd2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 056_settings_ui_manager (address-natural: after set_menu_item_state 0x103c3cec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103c3dd2(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0;
  if (*(int *)(param_1 + 0x18) == 0x1090017) {
    *(uint8_t *)(param_1 + 0x21) = 0x11;
  }
  else if (*(int *)(param_1 + 0x18) == 0x1090031) {
    *(uint8_t *)(param_1 + 0x21) = 0x12;
  }
  return *(uint8_t *)(param_1 + 0x21);
}
