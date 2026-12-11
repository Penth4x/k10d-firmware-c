/* @k10d FUN_1044aa44 @ 0x1044aa44
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after sdhc_set_block_size 0x1044a9ec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044aa44(int param_1,uint16_t param_2)

{
  DAT_00000300 = 0;
  *(uint16_t *)(*(int *)(param_1 + 8) + 6) = param_2;
  return;
}
