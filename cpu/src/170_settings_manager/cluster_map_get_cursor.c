/* @k10d cluster_map_get_cursor @ 0x1047e486
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 170_settings_manager (address-natural: after cluster_map_set_cursor 0x1047e480)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t cluster_map_get_cursor(int param_1)

{
  return *(uint32_t *)(param_1 + 8);
}
