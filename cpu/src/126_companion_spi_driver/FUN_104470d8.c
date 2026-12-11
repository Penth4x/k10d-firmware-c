/* @k10d FUN_104470d8 @ 0x104470d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after free_heap_if_flagged_10447066 0x10447066)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_104470d8(byte *param_1)

{
  return (int)(uint)*param_1 >> 2 & 0xf;
}
