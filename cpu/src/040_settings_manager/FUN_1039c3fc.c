/* @k10d FUN_1039c3fc @ 0x1039c3fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after init_object_with_seven_handles 0x1039c1ee)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1039c3fc(int param_1)

{
  return *(uint32_t *)(param_1 + 0x24);
}
