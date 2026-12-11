/* @k10d FUN_1044ec74 @ 0x1044ec74
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 136 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_dat_40100b00_flag 0x1044ec48)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044ec74(uint32_t param_1,ushort *param_2)

{
  DAT_40100b02 = *param_2 & 0x1ff;
  DAT_40100b04 = param_2[1] & 0x1ff;
  DAT_40100b06 = param_2[2] & 0x1ff;
  DAT_40100b08 = param_2[3] & 0x1ff;
  DAT_40100b0a = param_2[4] & 0x1ff;
  DAT_40100b0c = param_2[5] & 0x1ff;
  DAT_40100b0e = param_2[6] & 0x1ff;
  DAT_40100b10 = param_2[7] & 0x1ff;
  DAT_40100b12 = param_2[8] & 0x1ff;
  return;
}
