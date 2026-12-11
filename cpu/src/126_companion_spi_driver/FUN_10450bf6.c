/* @k10d FUN_10450bf6 @ 0x10450bf6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10450bf6(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c06;
  uVar1 = uVar1 & 0x8773;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x2000;
  }
  DAT_40100c06 = uVar1;
  return;
}
