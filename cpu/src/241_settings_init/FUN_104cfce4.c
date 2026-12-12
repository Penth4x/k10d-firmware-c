/* @k10d FUN_104cfce4 @ 0x104cfce4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 241_settings_init (address-natural: after FUN_104cfcd8 0x104cfcd8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104cfce4(int param_1)

{
  return *(uint8_t *)(param_1 + 5);
}
