/* @k10d FUN_103d1b2c @ 0x103d1b2c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 070_settings_ui_manager (address-natural: after set_setting_from_ram_byte_103d1a1a 0x103d1a1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103d1b2c(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x21) = param_2;
  return;
}
