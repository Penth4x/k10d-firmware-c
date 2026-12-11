/* @k10d FUN_104535dc @ 0x104535dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104535dc(uint32_t param_1,uint32_t param_2)

{
  DAT_40030005 = (char)((uint)param_2 >> 8);
  DAT_40030006 = (char)param_2;
  return;
}
