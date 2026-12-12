/* @k10d FUN_10482d5c @ 0x10482d5c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 176_key_screen_registry (address-natural: after dispatch_virtual_slot_10_10482d06 0x10482d06)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_10482d5c(int param_1)

{
  return *(uint8_t *)(param_1 + 0x28);
}
