/* @k10d FUN_103d95a8 @ 0x103d95a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 078_settings_menu_ui (address-natural: after update_mode_indicator_byte 0x103d93fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103d95a8(int param_1)

{
  return *(uint8_t *)(param_1 + 0x23);
}
