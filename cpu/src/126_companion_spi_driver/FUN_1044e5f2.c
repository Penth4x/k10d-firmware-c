/* @k10d FUN_1044e5f2 @ 0x1044e5f2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044e5f2(uint32_t param_1,uint16_t param_2,short param_3,ushort param_4,short param_5,
                 ushort param_6)

{
  DAT_40100300 = param_2;
  DAT_40100302 = param_3 << 8 | param_4;
  DAT_40100304 = param_5 << 0xc | param_6;
  return;
}
