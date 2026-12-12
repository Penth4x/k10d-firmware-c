/* @k10d FUN_103c6ecc @ 0x103c6ecc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 056_settings_ui_manager (address-natural: after register_menu_items_by_type_103c6da8 0x103c6da8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103c6ecc(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0;
  if (*(int *)(param_1 + 0x18) == 0x10d0016) {
    *(uint8_t *)(param_1 + 0x21) = 0x17;
  }
  else if (*(int *)(param_1 + 0x18) == 0x10d002a) {
    *(uint8_t *)(param_1 + 0x21) = 0x18;
  }
  return *(uint8_t *)(param_1 + 0x21);
}
