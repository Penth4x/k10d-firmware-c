/* @k10d FUN_1050709e @ 0x1050709e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 269_display_channel_manager (address-natural: after FUN_10507092 0x10507092)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1050709e(int param_1)

{
  *(uint8_t *)(param_1 + 8) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  return;
}
