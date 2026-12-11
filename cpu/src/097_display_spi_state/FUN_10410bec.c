/* @k10d FUN_10410bec @ 0x10410bec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 097_display_spi_state (address-natural: after write_low_nibble_and_call_helper 0x10410bc8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_10410bec(int param_1)

{
  return *(uint16_t *)(param_1 + 0xcc);
}
