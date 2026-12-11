/* @k10d FUN_1052d6a8 @ 0x1052d6a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 288_settings_manager (address-natural: after set_byte_at_offset_0x20b 0x1052d688)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_1052d6a8(int param_1)

{
  return *(uint8_t *)(param_1 + 0x206);
}
