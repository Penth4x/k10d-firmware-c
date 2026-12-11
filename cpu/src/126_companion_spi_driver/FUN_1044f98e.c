/* @k10d FUN_1044f98e @ 0x1044f98e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044f98e(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_401005e0 = *param_2 & 0x3ffc;
  DAT_401005e2 = param_2[1] & 0x3ffc;
  DAT_401005e4 = param_2[2] & 0x3ffc;
  DAT_401005e6 = param_2[3] & 0x3ffc;
  DAT_401005e8 = param_2[4] & 0x3ffc;
  DAT_401005ea = param_2[5] & 0x3ffc;
  DAT_401005ec = param_2[6] & 0x3ffc;
  DAT_401005ee = param_2[7] & 0x3ffc;
  DAT_401005f0 = param_2[8] & 0x3ffc;
  DAT_401005f2 = *param_3 & 0xffc;
  DAT_401005f4 = param_3[1] & 0xffc;
  DAT_401005f6 = param_3[2] & 0xffc;
  DAT_401005f8 = param_3[3] & 0xffc;
  DAT_401005fa = param_3[4] & 0xffc;
  DAT_401005fc = param_3[5] & 0xffc;
  return;
}
