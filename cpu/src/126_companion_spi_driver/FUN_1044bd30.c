/* @k10d FUN_1044bd30 @ 0x1044bd30
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 126_companion_spi_driver (address-natural: after extract_two_bit_field 0x1044bc7e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_1044bd30(int param_1)

{
  return (int)(uint)*(byte *)(param_1 + 0xe) >> 5 & 1;
}
