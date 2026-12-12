/* @k10d FUN_103f6294 @ 0x103f6294
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 088_capture_settings_menu (address-natural: after build_menu_items_for_mode_103f58f2 0x103f58f2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103f6294(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x21) = param_2;
  return;
}
