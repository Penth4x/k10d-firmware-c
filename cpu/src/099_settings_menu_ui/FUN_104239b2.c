/* @k10d FUN_104239b2 @ 0x104239b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after build_menu_with_three_items 0x10423750)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104239b2(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x28) = param_2;
  return;
}
