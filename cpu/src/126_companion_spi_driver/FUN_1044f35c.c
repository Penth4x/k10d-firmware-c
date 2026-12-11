/* @k10d FUN_1044f35c @ 0x1044f35c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044f35c(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)

{
  DAT_40100528 = param_2 & 0xfff;
  DAT_4010052a = param_3 & 0xfff;
  DAT_4010052c = param_4 & 0xfff;
  DAT_4010052e = param_5 & 0xfff;
  return;
}
