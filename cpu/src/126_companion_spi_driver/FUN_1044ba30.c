/* @k10d FUN_1044ba30 @ 0x1044ba30
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after read_first_byte_1044ba24 0x1044ba24)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_1044ba30(int param_1)

{
  return *(uint8_t *)(param_1 + 8);
}
