/* @k10d FUN_1044f4be @ 0x1044f4be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044f4be(uint32_t param_1,int param_2,int param_3,int param_4,uint param_5,int param_6)

{
  DAT_40100540 = param_2 << 0xc | param_3 << 8 | param_4 << 4 | param_5 | param_6 << 0x1c;
  return;
}
