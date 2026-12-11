/* @k10d FUN_103c7e8a @ 0x103c7e8a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 058_settings_menu_ui (address-natural: after store_value_and_invoke_virtual_zero 0x103c7e28)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103c7e8a(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 5;
  return 5;
}
