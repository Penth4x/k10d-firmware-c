/* @k10d FUN_1044d81e @ 0x1044d81e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_masked_value_to_dat_1044d7c4 0x1044d7c4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d81e(uint32_t param_1,ushort param_2)

{
  DAT_4012810e = param_2 & 0x1f;
  return;
}
