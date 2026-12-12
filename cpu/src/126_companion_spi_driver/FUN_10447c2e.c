/* @k10d FUN_10447c2e @ 0x10447c2e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after toggle_control_flag_and_notify 0x10447bdc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10447c2e(int param_1)

{
  return *(uint32_t *)(param_1 + 0x120);
}
