/* @k10d FUN_10432dce @ 0x10432dce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 117_event_context_manager (address-natural: after store_value_at_offset_0x3c 0x10432dc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_10432dce(int param_1)

{
  return *(int *)(param_1 + 0x3c) != 0;
}
