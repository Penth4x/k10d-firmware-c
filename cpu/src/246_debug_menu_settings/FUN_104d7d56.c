/* @k10d FUN_104d7d56 @ 0x104d7d56
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 246_debug_menu_settings (address-natural: after call_helper_with_offset_arg_104d7d34 0x104d7d34)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d7d56(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x2f3) = param_2;
  return;
}
