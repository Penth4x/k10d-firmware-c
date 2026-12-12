/* @k10d FUN_103f1f6c @ 0x103f1f6c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 087_settings_ui_manager (address-natural: after get_setting_option_pair 0x103f1f02)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103f1f6c(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x5d;
  return 0x5d;
}
