/* @k10d settings_snap_get_header_b @ 0x1046c7e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 152_settings_manager (address-natural: after settings_snap_set_header_b 0x1046c7dc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t settings_snap_get_header_b(int param_1)

{
  return *(uint32_t *)(param_1 + 4);
}
