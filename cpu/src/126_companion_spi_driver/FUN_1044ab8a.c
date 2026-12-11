/* @k10d FUN_1044ab8a @ 0x1044ab8a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 126_companion_spi_driver (address-natural: after sdhc_buffer_port_addr 0x1044ab58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_1044ab8a(int param_1)

{
  DAT_00000300 = 0;
  return (*(uint *)(*(int *)(param_1 + 8) + 0x24) & 0xf00000) != 0;
}
