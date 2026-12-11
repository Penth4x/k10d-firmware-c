/* @k10d FUN_10478e4c @ 0x10478e4c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 167_settings_manager (address-natural: after dispatch_state_based_on_flag_10478e08 0x10478e08)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10478e4c(int param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x18) = param_2;
  *(uint32_t *)(param_1 + 0x1c) = param_3;
  return;
}
