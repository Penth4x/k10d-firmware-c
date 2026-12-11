/* @k10d FUN_1044e930 @ 0x1044e930
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044e930(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_4010080e;
  DAT_4010080e = uVar1 & 0x1f | (param_2 & 0x1f) << 8;
  return;
}
