/* @k10d FUN_1044f38a @ 0x1044f38a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044f38a(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)

{
  DAT_40100530 = param_2 & 0xfff;
  DAT_40100532 = param_3 & 0xfff;
  DAT_40100534 = param_4 & 0xfff;
  DAT_40100536 = param_5 & 0xfff;
  return;
}
