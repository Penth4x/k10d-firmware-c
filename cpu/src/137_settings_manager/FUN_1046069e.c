/* @k10d FUN_1046069e @ 0x1046069e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after read_byte_at_offset_10460694 0x10460694)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_1046069e(int param_1,int param_2)

{
  return *(char *)(param_1 + 4 + param_2) != '\0';
}
