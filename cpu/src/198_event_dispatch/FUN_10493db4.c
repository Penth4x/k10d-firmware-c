/* @k10d FUN_10493db4 @ 0x10493db4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 198_event_dispatch (address-natural: after write_field_at_offset_four_10493da0 0x10493da0)
 * purpose:
 *   Reached from the candidate only through 13 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10493db4(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 9) = param_2;
  return;
}
