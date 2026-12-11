/* @k10d FUN_1044b222 @ 0x1044b222
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 126_companion_spi_driver (address-natural: after toggle_bit0_of_struct_field_1044b1d8 0x1044b1d8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044b222(int param_1,byte param_2)

{
  DAT_00000300 = 0;
  *(byte *)(*(int *)(param_1 + 8) + 0x2e) = param_2 & 0xf;
  return;
}
