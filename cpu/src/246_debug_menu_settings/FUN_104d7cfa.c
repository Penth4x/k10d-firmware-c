/* @k10d FUN_104d7cfa @ 0x104d7cfa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 246_debug_menu_settings (address-natural: after advance_index_and_call_handler 0x104d7ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104d7cfa(int param_1)

{
  return *(uint8_t *)(param_1 + 0x2f0);
}
