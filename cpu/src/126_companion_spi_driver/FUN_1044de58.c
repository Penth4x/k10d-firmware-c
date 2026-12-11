/* @k10d FUN_1044de58 @ 0x1044de58
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044de58(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4)

{
  DAT_40128348 = param_2 & 0x1fc;
  DAT_4012834a = param_3 & 0x7c;
  DAT_4012834c = param_4 & 0x7c;
  return;
}
