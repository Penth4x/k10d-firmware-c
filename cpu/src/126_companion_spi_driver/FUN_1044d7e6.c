/* @k10d FUN_1044d7e6 @ 0x1044d7e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_masked_value_to_dat_1044d7c4 0x1044d7c4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d7e6(uint32_t param_1,short param_2,short param_3)

{
  DAT_4012810c = param_2 << 0xc | param_3 << 6;
  return;
}
