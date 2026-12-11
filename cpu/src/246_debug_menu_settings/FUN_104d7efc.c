/* @k10d FUN_104d7efc @ 0x104d7efc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 246_debug_menu_settings (address-natural: after call_helper_with_field_0x20_104d7ef0 0x104d7ef0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d7efc(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x24) = param_2;
  return;
}
