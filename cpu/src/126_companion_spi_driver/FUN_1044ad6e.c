/* @k10d FUN_1044ad6e @ 0x1044ad6e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_flag_bit_in_nested_struct 0x1044ad52)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_1044ad6e(int param_1)

{
  DAT_00000300 = 0;
  return *(uint *)(*(int *)(param_1 + 8) + 0x24) & 0x1ff0f07;
}
