/* @k10d FUN_103e82dc @ 0x103e82dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 083_settings_menu_ui (address-natural: after get_setting_mode_pair_103e8272 0x103e8272)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103e82dc(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x4d;
  return 0x4d;
}
