/* @k10d FUN_103c6ec6 @ 0x103c6ec6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 056_settings_ui_manager (address-natural: after register_menu_items_by_type_103c6da8 0x103c6da8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103c6ec6(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  return;
}
