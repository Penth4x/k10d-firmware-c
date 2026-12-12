/* @k10d FUN_103d2280 @ 0x103d2280
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 071_settings_ui_manager (address-natural: after get_mode_specific_setting_id_103d21ea 0x103d21ea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d2280(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x54;
  return 0x54;
}
