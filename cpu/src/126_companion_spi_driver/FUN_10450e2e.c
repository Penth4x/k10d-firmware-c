/* @k10d FUN_10450e2e @ 0x10450e2e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10450e2e(uint32_t param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c00;
  DAT_40100c00 = uVar1 & 0xf800 | (param_2 & 0xf) << 4 | param_3 & 0xf;
  return;
}
