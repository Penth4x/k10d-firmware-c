/* @k10d FUN_10470040 @ 0x10470040
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 160_sr_dust_removal (address-natural: after wait_for_flag_with_timeout_1046ffca 0x1046ffca)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10470040(int param_1)

{
  *(uint8_t *)(param_1 + 0x13) = 1;
  return;
}
