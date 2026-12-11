/* @k10d FUN_1042845e @ 0x1042845e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 107_settings_manager (address-natural: after get_field_by_flag_10428436 0x10428436)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_1042845e(int param_1)

{
  return *(uint16_t *)(param_1 + 0x1a);
}
