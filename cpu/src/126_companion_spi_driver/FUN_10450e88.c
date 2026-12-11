/* @k10d FUN_10450e88 @ 0x10450e88
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10450e88(uint32_t param_1,short param_2,ushort param_3)

{
  DAT_40100c02 = param_2 << 8 | param_3 & 0xff;
  return;
}
