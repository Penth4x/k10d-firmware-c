/* @k10d FUN_103de0b4 @ 0x103de0b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 080_settings_ui_manager (address-natural: after get_setting_mode_pair_103de04a 0x103de04a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103de0b4(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x5c;
  return 0x5c;
}
