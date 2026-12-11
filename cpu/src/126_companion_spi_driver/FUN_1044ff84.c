/* @k10d FUN_1044ff84 @ 0x1044ff84
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044ff84(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_401006c0 = *param_2 & 0x3ffc;
  DAT_401006c2 = param_2[1] & 0x3ffc;
  DAT_401006c4 = param_2[2] & 0x3ffc;
  DAT_401006c6 = param_2[3] & 0x3ffc;
  DAT_401006c8 = param_2[4] & 0x3ffc;
  DAT_401006ca = param_2[5] & 0x3ffc;
  DAT_401006cc = param_2[6] & 0x3ffc;
  DAT_401006ce = param_2[7] & 0x3ffc;
  DAT_401006d0 = param_2[8] & 0x3ffc;
  DAT_401006d2 = *param_3 & 0xffc;
  DAT_401006d4 = param_3[1] & 0xffc;
  DAT_401006d6 = param_3[2] & 0xffc;
  DAT_401006d8 = param_3[3] & 0xffc;
  DAT_401006da = param_3[4] & 0xffc;
  DAT_401006dc = param_3[5] & 0xffc;
  return;
}
