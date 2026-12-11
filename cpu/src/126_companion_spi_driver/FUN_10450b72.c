/* @k10d FUN_10450b72 @ 0x10450b72
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10450b72(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c04;
  DAT_40100c04 = uVar1 & 0x8f70 | param_2 & 3;
  return;
}
