/* @k10d FUN_10476d2e @ 0x10476d2e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 167_settings_manager (address-natural: after read_offset_0x12_field 0x10476d26)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_10476d2e(int param_1)

{
  return *(uint16_t *)(param_1 + 0x10);
}
