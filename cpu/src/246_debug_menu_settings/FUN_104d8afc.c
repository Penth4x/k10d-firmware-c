/* @k10d FUN_104d8afc @ 0x104d8afc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 246_debug_menu_settings (address-natural: after add_offset_to_pointer_104d8ad0 0x104d8ad0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104d8afc(int param_1)

{
  return *(uint32_t *)(param_1 + 0x8bc);
}
