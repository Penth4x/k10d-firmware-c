/* @k10d FUN_10435d38 @ 0x10435d38
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_10435d38(int param_1)

{
  return *(uint16_t *)(param_1 + 0x12);
}
