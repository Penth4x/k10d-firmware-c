/* @k10d FUN_103d959e @ 0x103d959e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 078_settings_menu_ui (address-natural: after update_mode_indicator_byte 0x103d93fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d959e(int param_1)

{
  *(uint8_t *)(param_1 + 0x22) = 0x28;
  return 0x28;
}
