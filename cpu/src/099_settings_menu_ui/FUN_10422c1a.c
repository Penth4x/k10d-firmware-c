/* @k10d FUN_10422c1a @ 0x10422c1a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_10422c1a(int param_1)

{
  return *(uint16_t *)(param_1 + 0x20);
}
