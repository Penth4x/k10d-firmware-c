/* @k10d FUN_10440eb0 @ 0x10440eb0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after init_struct_with_zeroed_fields 0x10440e42)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10440eb0(int param_1)

{
  **(byte **)(param_1 + 0x24) = **(byte **)(param_1 + 0x24) & 0xfd;
  return;
}
