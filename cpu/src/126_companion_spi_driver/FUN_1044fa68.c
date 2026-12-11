/* @k10d FUN_1044fa68 @ 0x1044fa68
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044fa68(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_40100600 = *param_2 & 0x3ffc;
  DAT_40100602 = param_2[1] & 0x3ffc;
  DAT_40100604 = param_2[2] & 0x3ffc;
  DAT_40100606 = param_2[3] & 0x3ffc;
  DAT_40100608 = param_2[4] & 0x3ffc;
  DAT_4010060a = param_2[5] & 0x3ffc;
  DAT_4010060c = param_2[6] & 0x3ffc;
  DAT_4010060e = param_2[7] & 0x3ffc;
  DAT_40100610 = param_2[8] & 0x3ffc;
  DAT_40100612 = *param_3 & 0xffc;
  DAT_40100614 = param_3[1] & 0xffc;
  DAT_40100616 = param_3[2] & 0xffc;
  DAT_40100618 = param_3[3] & 0xffc;
  DAT_4010061a = param_3[4] & 0xffc;
  DAT_4010061c = param_3[5] & 0xffc;
  return;
}
