/* @k10d FUN_1044ea3e @ 0x1044ea3e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 114 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044ea3e(uint32_t param_1,ushort *param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100900;
  DAT_40100900 = uVar1 & 0xc000 | *param_2 & 0xff;
  DAT_40100902 = param_2[1] & 0x3f;
  DAT_40100904 = param_2[2] & 0x3f;
  DAT_40100906 = param_2[3] & 0x3f;
  DAT_40100908 = param_2[4] & 0x1f;
  DAT_4010090a = param_2[5] & 0x3f;
  return;
}
