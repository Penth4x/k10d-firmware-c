/* @k10d FUN_103bcbc4 @ 0x103bcbc4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 054_settings_menu_manager (address-natural: after FUN_103bcb8c 0x103bcb8c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103bcbc4(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x35) = param_2;
  return;
}
