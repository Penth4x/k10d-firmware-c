/* @k10d FUN_1045c816 @ 0x1045c816
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 129_settings_pair_manager (address-natural: after FUN_1045c808 0x1045c808)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_1045c816(int param_1)

{
  return 0xb < *(byte *)(param_1 + 5);
}
