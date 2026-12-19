/* @k10d svc_set_cancel_flag @ 0x1046fd04
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 159_sr_dust_removal (address-natural: after run_release_cycles_1046f9e4 0x1046f9e4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void svc_set_cancel_flag(int param_1)

{
  *(uint8_t *)(param_1 + 0x10) = 1;
  return;
}
