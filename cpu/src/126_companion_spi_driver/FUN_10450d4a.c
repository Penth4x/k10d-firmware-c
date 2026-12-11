/* @k10d FUN_10450d4a @ 0x10450d4a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10450d4a(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c00;
  uVar1 = uVar1 & 0xd8ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x2000;
  }
  DAT_40100c00 = uVar1;
  return;
}
