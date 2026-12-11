/* @k10d FUN_1044fcf6 @ 0x1044fcf6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044fcf6(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_40100660 = *param_2 & 0x3ffc;
  DAT_40100662 = param_2[1] & 0x3ffc;
  DAT_40100664 = param_2[2] & 0x3ffc;
  DAT_40100666 = param_2[3] & 0x3ffc;
  DAT_40100668 = param_2[4] & 0x3ffc;
  DAT_4010066a = param_2[5] & 0x3ffc;
  DAT_4010066c = param_2[6] & 0x3ffc;
  DAT_4010066e = param_2[7] & 0x3ffc;
  DAT_40100670 = param_2[8] & 0x3ffc;
  DAT_40100672 = *param_3 & 0xffc;
  DAT_40100674 = param_3[1] & 0xffc;
  DAT_40100676 = param_3[2] & 0xffc;
  DAT_40100678 = param_3[3] & 0xffc;
  DAT_4010067a = param_3[4] & 0xffc;
  DAT_4010067c = param_3[5] & 0xffc;
  return;
}
