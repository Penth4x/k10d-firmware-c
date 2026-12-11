/* @k10d FUN_10447378 @ 0x10447378
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 126_companion_spi_driver (address-natural: after free_heap_if_flagged_10447356 0x10447356)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_10447378(int param_1)

{
  return (uint)*(byte *)(param_1 + 0xd7) << 0x18 | (uint)*(byte *)(param_1 + 0xd6) << 0x10 |
         (uint)*(byte *)(param_1 + 0xd5) << 8 | (uint)*(byte *)(param_1 + 0xd4);
}
