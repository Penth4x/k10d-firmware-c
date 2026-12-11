/* @k10d FUN_1041b790 @ 0x1041b790
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_at_offset_0x84_1041b770 0x1041b770)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_1041b790(uint32_t param_1,int param_2)

{
  return param_2 + 0xfU & 0xfffffff0;
}
