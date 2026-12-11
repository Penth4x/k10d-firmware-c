/* @k10d FUN_10441836 @ 0x10441836
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_then_helper_1044173c 0x1044173c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10441836(int param_1)

{
  **(byte **)(param_1 + 0x10) = **(byte **)(param_1 + 0x10) | 0x80;
  return;
}
