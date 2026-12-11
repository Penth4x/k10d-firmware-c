/* @k10d FUN_103c8bf6 @ 0x103c8bf6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 060_settings_menu_ui (address-natural: after select_char_based_offset 0x103c8a08)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103c8bf6(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x20) = param_2;
  return;
}
