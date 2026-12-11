/* @k10d FUN_10398cf0 @ 0x10398cf0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after call_three_object_helpers 0x10398cc2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10398cf0(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0xe4) = param_2;
  return;
}
