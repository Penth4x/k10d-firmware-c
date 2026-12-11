/* @k10d FUN_10399fb8 @ 0x10399fb8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after reset_and_select_channel_10399eb0 0x10399eb0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10399fb8(int param_1)

{
  return *(uint32_t *)(param_1 + 0x24);
}
