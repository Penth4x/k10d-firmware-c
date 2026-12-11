/* @k10d FUN_104eabfc @ 0x104eabfc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 255_debug_menu_settings (address-natural: after call_four_initializers_104eabd0 0x104eabd0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104eabfc(int param_1)

{
  return *(uint32_t *)(param_1 + 0xc);
}
