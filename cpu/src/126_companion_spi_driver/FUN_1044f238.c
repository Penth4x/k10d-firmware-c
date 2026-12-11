/* @k10d FUN_1044f238 @ 0x1044f238
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 136 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044f238(uint32_t param_1,ushort *param_2)

{
  DAT_40100500 = *param_2 & 0x1ff;
  DAT_40100502 = param_2[1] & 0x1ff;
  DAT_40100504 = param_2[2] & 0x1ff;
  DAT_40100506 = param_2[3] & 0x1ff;
  DAT_40100508 = param_2[4] & 0x1ff;
  DAT_4010050a = param_2[5] & 0x1ff;
  DAT_4010050c = param_2[6] & 0x1ff;
  DAT_4010050e = param_2[7] & 0x1ff;
  DAT_40100510 = param_2[8] & 0x1ff;
  return;
}
