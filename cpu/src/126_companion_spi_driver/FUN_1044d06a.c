/* @k10d FUN_1044d06a @ 0x1044d06a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d06a(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0002;
  uVar1 = uVar1 & 0x6683;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x40;
  }
  DAT_400d0002 = uVar1;
  return;
}
