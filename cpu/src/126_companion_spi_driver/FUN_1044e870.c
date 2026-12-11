/* @k10d FUN_1044e870 @ 0x1044e870
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 98 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044e870(uint32_t param_1,ushort *param_2)

{
  DAT_40100802 = *param_2 & 0xffc;
  DAT_40100804 = param_2[1] & 0x3fc;
  DAT_40100806 = param_2[2] & 0x3fc;
  DAT_40100808 = param_2[3] & 0x3fc;
  DAT_4010080a = param_2[4] & 0x3fc;
  DAT_4010080c = param_2[5] & 0x3fc;
  return;
}
