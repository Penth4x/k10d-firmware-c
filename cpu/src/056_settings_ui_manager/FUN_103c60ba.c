/* @k10d FUN_103c60ba @ 0x103c60ba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 056_settings_ui_manager (address-natural: after register_menu_item_pair_103c5fd4 0x103c5fd4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103c60ba(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0;
  if (*(int *)(param_1 + 0x18) == 0x10b0017) {
    *(uint8_t *)(param_1 + 0x21) = 0x15;
  }
  else if (*(int *)(param_1 + 0x18) == 0x10b0030) {
    *(uint8_t *)(param_1 + 0x21) = 0x16;
  }
  return *(uint8_t *)(param_1 + 0x21);
}
