/* @k10d FUN_1044b4a2 @ 0x1044b4a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_flag_bits_in_struct_1044b47e 0x1044b47e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044b4a2(int param_1,ushort param_2)

{
  DAT_00000300 = 0;
  DAT_00000300 = 0;
  *(ushort *)(*(int *)(param_1 + 8) + 0x36) =
       *(ushort *)(*(int *)(param_1 + 8) + 0x36) & (param_2 & 0x1ff ^ 0xffff);
  return;
}
