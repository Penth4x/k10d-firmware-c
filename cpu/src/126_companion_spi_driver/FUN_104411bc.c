/* @k10d FUN_104411bc @ 0x104411bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after init_object_with_mode_and_flags 0x104410a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104411bc(int param_1)

{
  **(byte **)(param_1 + 0x2c) = **(byte **)(param_1 + 0x2c) & 0xfd;
  return;
}
