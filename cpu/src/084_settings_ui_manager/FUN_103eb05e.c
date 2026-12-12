/* @k10d FUN_103eb05e @ 0x103eb05e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 084_settings_ui_manager (address-natural: after get_setting_index_by_id_103eafde 0x103eafde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103eb05e(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x56;
  return 0x56;
}
