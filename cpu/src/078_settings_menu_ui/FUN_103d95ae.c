/* @k10d FUN_103d95ae @ 0x103d95ae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 078_settings_menu_ui (address-natural: after update_mode_indicator_byte 0x103d93fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103d95ae(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x22) = param_2;
  return;
}
