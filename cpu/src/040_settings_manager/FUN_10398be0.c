/* @k10d FUN_10398be0 @ 0x10398be0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after read_offset_0x28_field 0x10398bd4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10398be0(int param_1)

{
  return *(uint32_t *)(param_1 + 0x2c);
}
