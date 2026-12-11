/* @k10d FUN_1044e67c @ 0x1044e67c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 136 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044e67c(uint32_t param_1,ushort *param_2)

{
  DAT_40100402 = *param_2 & 0xfff;
  DAT_40100404 = param_2[1] & 0xfff;
  DAT_40100406 = param_2[2] & 0xfff;
  DAT_40100408 = param_2[3] & 0xfff;
  DAT_4010040a = param_2[4] & 0xfff;
  DAT_4010040c = param_2[5] & 0xfff;
  DAT_4010040e = param_2[6] & 0xfff;
  DAT_40100410 = param_2[7] & 0xfff;
  DAT_40100412 = param_2[8] & 0xfff;
  return;
}
