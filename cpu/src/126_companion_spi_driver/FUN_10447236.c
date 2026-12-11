/* @k10d FUN_10447236 @ 0x10447236
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 126_companion_spi_driver (address-natural: after sd_csd_c_size_mult 0x10447196)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_10447236(int param_1)

{
  return (int)(uint)*(byte *)(param_1 + 0xe) >> 5 & 1;
}
