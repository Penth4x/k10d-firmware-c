/* @k10d FUN_1044d3de @ 0x1044d3de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 68 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d3de(uint32_t param_1,ushort param_2,short param_3,short param_4,byte param_5)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0070;
  DAT_400d0070 = uVar1 & 0xff00 | param_2 & 0xff;
  uVar1 = DAT_400d0070;
  DAT_400d0070 = uVar1 & 0xff | param_3 << 8;
  uVar1 = DAT_400d0072;
  DAT_400d0072 = uVar1 & 0xff | param_4 << 8;
  uVar1 = DAT_400d0072;
  DAT_400d0072 = uVar1 & 0xff00 | (ushort)param_5;
  return;
}
