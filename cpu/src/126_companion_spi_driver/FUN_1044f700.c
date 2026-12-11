/* @k10d FUN_1044f700 @ 0x1044f700
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044f700(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_40100580 = *param_2 & 0x3ffc;
  DAT_40100582 = param_2[1] & 0x3ffc;
  DAT_40100584 = param_2[2] & 0x3ffc;
  DAT_40100586 = param_2[3] & 0x3ffc;
  DAT_40100588 = param_2[4] & 0x3ffc;
  DAT_4010058a = param_2[5] & 0x3ffc;
  DAT_4010058c = param_2[6] & 0x3ffc;
  DAT_4010058e = param_2[7] & 0x3ffc;
  DAT_40100590 = param_2[8] & 0x3ffc;
  DAT_40100592 = *param_3 & 0xffc;
  DAT_40100594 = param_3[1] & 0xffc;
  DAT_40100596 = param_3[2] & 0xffc;
  DAT_40100598 = param_3[3] & 0xffc;
  DAT_4010059a = param_3[4] & 0xffc;
  DAT_4010059c = param_3[5] & 0xffc;
  return;
}
