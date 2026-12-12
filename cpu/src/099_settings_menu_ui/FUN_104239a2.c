/* @k10d FUN_104239a2 @ 0x104239a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 099_settings_menu_ui (address-natural: after build_menu_with_three_items 0x10423750)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104239a2(int param_1)

{
  *(uint8_t *)(param_1 + 0x28) = 0x68;
  return 0x68;
}
