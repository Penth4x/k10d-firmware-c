/* @k10d FUN_1044b27c @ 0x1044b27c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 126_companion_spi_driver (address-natural: after toggle_bit0_of_struct_field_1044b1d8 0x1044b1d8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_1044b27c(int param_1)

{
  DAT_00000300 = 0;
  return (*(byte *)(*(int *)(param_1 + 8) + 0x2f) & 4) != 0;
}
