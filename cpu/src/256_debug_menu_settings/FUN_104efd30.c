/* @k10d FUN_104efd30 @ 0x104efd30
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 256_debug_menu_settings (address-natural: after store_param_and_call_helper 0x104efd0c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104efd30(int param_1)

{
  return *(uint8_t *)(param_1 + 0x42);
}
