/* @k10d FUN_103e4478 @ 0x103e4478
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 082_settings_menu_ui (address-natural: after call_single_helper_103e4466 0x103e4466)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103e4478(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x2c) = param_2;
  return;
}
