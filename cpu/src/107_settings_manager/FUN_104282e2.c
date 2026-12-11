/* @k10d FUN_104282e2 @ 0x104282e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 107_settings_manager (address-natural: after write_magic_to_offset_0x340 0x104282b8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_104282e2(int param_1)

{
  return *(int *)(param_1 + 0x340) == -0x5aa5a55b;
}
