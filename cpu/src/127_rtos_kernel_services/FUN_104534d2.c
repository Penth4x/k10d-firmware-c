/* @k10d FUN_104534d2 @ 0x104534d2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104534d2(uint32_t param_1,byte param_2,byte param_3,byte param_4,char param_5)

{
  DAT_40030003 = param_2 & 3 | (param_3 & 3) << 2 | (param_4 & 3) << 4 | param_5 << 6;
  return;
}
