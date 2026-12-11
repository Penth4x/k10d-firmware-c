/* @k10d FUN_1039c3f6 @ 0x1039c3f6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after init_object_with_seven_handles 0x1039c1ee)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1039c3f6(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x24) = param_2;
  return;
}
