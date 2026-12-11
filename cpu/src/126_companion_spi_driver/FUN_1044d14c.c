/* @k10d FUN_1044d14c @ 0x1044d14c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d14c(uint32_t param_1,uint param_2)

{
  DAT_400d0018 = param_2 & 0x3ffffff0;
  return;
}
