/* @k10d FUN_103f628e @ 0x103f628e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 088_capture_settings_menu (address-natural: after build_menu_items_for_mode_103f58f2 0x103f58f2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103f628e(int param_1)

{
  return *(uint8_t *)(param_1 + 0x32);
}
