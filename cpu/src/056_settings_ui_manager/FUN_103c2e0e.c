/* @k10d FUN_103c2e0e @ 0x103c2e0e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 056_settings_ui_manager (address-natural: after get_setting_option_pointer 0x103c2b0a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103c2e0e(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x21) = param_2;
  return;
}
