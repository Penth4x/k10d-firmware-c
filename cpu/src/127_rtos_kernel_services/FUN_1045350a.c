/* @k10d FUN_1045350a @ 0x1045350a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 60 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045350a(uint32_t param_1,byte param_2,byte param_3,byte param_4,byte param_5)

{
  byte bVar1;
  
  bVar1 = DAT_40030004;
  DAT_40030004 = bVar1 & 0xaa |
                 param_2 & 1 | (param_3 & 1) << 2 | (param_4 & 1) << 4 | (param_5 & 1) << 6;
  return;
}
