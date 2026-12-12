/* @k10d FUN_103d7afc @ 0x103d7afc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 077_settings_menu_ui (address-natural: after get_setting_index_by_mode_103d7a9e 0x103d7a9e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103d7afc(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x18) = param_2;
  return;
}
