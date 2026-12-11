/* @k10d FUN_1044cf6e @ 0x1044cf6e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044cf6e(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0002;
  uVar1 = uVar1 & 0x26c3;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  DAT_400d0002 = uVar1;
  return;
}
