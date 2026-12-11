/* @k10d FUN_104d7d2c @ 0x104d7d2c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 246_debug_menu_settings (address-natural: after call_helper_with_offset_arg_104d7d02 0x104d7d02)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104d7d2c(int param_1)

{
  return *(uint8_t *)(param_1 + 0x2f2);
}
