/* @k10d FUN_10493da6 @ 0x10493da6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 198_event_dispatch (address-natural: after write_field_at_offset_four_10493da0 0x10493da0)
 * purpose:
 *   Reached from the candidate only through 19 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10493da6(int param_1)

{
  return *(uint32_t *)(param_1 + 4);
}
