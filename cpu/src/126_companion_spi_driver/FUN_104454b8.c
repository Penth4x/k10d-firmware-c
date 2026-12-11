/* @k10d FUN_104454b8 @ 0x104454b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_masked_value_to_mmio_104454a8 0x104454a8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104454b8(uint32_t param_1,uint param_2)

{
  DAT_40040314 = param_2 & 0xc0ffffff;
  return;
}
