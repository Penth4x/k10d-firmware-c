/* @k10d FUN_10422cb0 @ 0x10422cb0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422caa 0x10422caa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10422cb0(int param_1)

{
  return *(uint32_t *)(param_1 + 0x6c);
}
