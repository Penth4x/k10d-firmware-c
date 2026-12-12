/* @k10d FUN_103e8a62 @ 0x103e8a62
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 083_settings_menu_ui (address-natural: after render_two_ui_elements 0x103e889e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103e8a62(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x3d;
  return 0x3d;
}
