/* @k10d FUN_1044e9f2 @ 0x1044e9f2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044e9f2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100900;
  uVar1 = uVar1 & 0x80ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  DAT_40100900 = uVar1;
  return;
}
