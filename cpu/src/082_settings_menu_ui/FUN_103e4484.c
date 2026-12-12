/* @k10d FUN_103e4484 @ 0x103e4484
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 082_settings_menu_ui (address-natural: after call_single_helper_103e4466 0x103e4466)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103e4484(int param_1)

{
  *(uint8_t *)(param_1 + 0x35) = 0x32;
  return 0x32;
}
