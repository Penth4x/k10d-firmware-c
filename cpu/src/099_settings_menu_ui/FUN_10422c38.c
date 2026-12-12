/* @k10d FUN_10422c38 @ 0x10422c38
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422c2c 0x10422c2c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10422c38(int param_1)

{
  return *(uint32_t *)(param_1 + 0x2c);
}
