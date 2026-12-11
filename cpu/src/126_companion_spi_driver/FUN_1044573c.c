/* @k10d FUN_1044573c @ 0x1044573c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_param2_to_dat_400403d4 0x10445732)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044573c(uint32_t param_1,uint param_2)

{
  DAT_400403dc = param_2 & 0xc0ffffff;
  return;
}
