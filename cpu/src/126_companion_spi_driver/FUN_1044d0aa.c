/* @k10d FUN_1044d0aa @ 0x1044d0aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d0aa(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0002;
  DAT_400d0002 = uVar1 & 0xfffc | 1;
  return;
}
