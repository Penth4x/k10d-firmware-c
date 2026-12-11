/* @k10d FUN_1044efd0 @ 0x1044efd0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044efd0(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100200;
  DAT_40100200 = uVar1 & 0xf3 | param_2 << 2;
  return;
}
