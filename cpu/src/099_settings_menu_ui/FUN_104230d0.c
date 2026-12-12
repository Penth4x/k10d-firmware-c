/* @k10d FUN_104230d0 @ 0x104230d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_two_virtual_calls_by_setting 0x10422f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104230d0(int param_1)

{
  *(uint8_t *)(param_1 + 0x15) = 0x65;
  return 0x65;
}
