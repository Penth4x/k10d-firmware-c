/* @k10d FUN_10453546 @ 0x10453546
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 64 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10453546(uint32_t param_1,byte param_2,byte param_3,byte param_4,char param_5)

{
  byte bVar1;
  
  bVar1 = DAT_40030004;
  DAT_40030004 = bVar1 & 0x55 |
                 (param_2 & 1) << 1 | (param_3 & 1) << 3 | (param_4 & 1) << 5 | param_5 << 7;
  return;
}
