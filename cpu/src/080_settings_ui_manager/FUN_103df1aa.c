/* @k10d FUN_103df1aa @ 0x103df1aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 080_settings_ui_manager (address-natural: after get_mode_specific_setting_id_103df032 0x103df032)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103df1aa(int param_1)

{
  if ((*(char *)(param_1 + 0x21) != '\x1a') && (*(char *)(param_1 + 0x21) != '\x1b')) {
    *(uint8_t *)(param_1 + 0x21) = 0x39;
  }
  return *(uint8_t *)(param_1 + 0x21);
}
