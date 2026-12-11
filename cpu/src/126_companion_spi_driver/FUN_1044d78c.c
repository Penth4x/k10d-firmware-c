/* @k10d FUN_1044d78c @ 0x1044d78c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_bits_8_10_of_dat_40128108 0x1044d758)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d78c(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40128108;
  DAT_40128108 = uVar1 & 7 | param_2 << 8;
  return;
}
