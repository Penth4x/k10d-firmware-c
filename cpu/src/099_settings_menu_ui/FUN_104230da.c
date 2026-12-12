/* @k10d FUN_104230da @ 0x104230da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_two_virtual_calls_by_setting 0x10422f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104230da(int param_1)

{
  return *(uint8_t *)(param_1 + 0x16);
}
