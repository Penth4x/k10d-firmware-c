/* @k10d FUN_1049200c @ 0x1049200c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 194_event_queue_manager (address-natural: after read_byte_at_offset_0x1d 0x10492006)
 * purpose:
 *   Reached from the candidate only through 46 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_1049200c(int param_1)

{
  return *(uint8_t *)(param_1 + 0x1c);
}
