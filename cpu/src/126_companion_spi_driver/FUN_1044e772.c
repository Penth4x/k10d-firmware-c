/* @k10d FUN_1044e772 @ 0x1044e772
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044e772(uint32_t param_1,short param_2,ushort param_3)

{
  DAT_40100700 = param_2 << 0xc | param_3;
  return;
}
