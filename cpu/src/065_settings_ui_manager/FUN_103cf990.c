/* @k10d FUN_103cf990 @ 0x103cf990
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 065_settings_ui_manager (address-natural: after get_setting_mode_pair_103cf926 0x103cf926)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103cf990(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x5f;
  return 0x5f;
}
