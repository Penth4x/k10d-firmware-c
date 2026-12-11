/* @k10d FUN_10475326 @ 0x10475326
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_10475306 0x10475306)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
short FUN_10475326(int param_1)

{
  return *(short *)(param_1 + 0x28) + 100;
}
