/* @k10d FUN_1041bd4c @ 0x1041bd4c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 097_display_spi_state (address-natural: after invoke_virtual_slot_two_1041bd2e 0x1041bd2e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1041bd4c(int param_1)

{
  *(uint8_t *)(param_1 + 0xa1) = 1;
  return;
}
