/* @k10d FUN_10435554 @ 0x10435554
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 125_display_sync_init (address-natural: after write_field_at_offset_four_1043554e 0x1043554e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_10435554(int param_1)

{
  return *(uint8_t *)(param_1 + 0xc);
}
