/* @k10d FUN_1044d9d8 @ 0x1044d9d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_masked_value_to_dat_40128210 0x1044d9b6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d9d8(uint32_t param_1,ushort param_2,short param_3,ushort param_4)

{
  DAT_40128212 = param_2 & 0x780 | param_3 << 0xd;
  DAT_40128214 = param_4 & 0x7e0;
  return;
}
