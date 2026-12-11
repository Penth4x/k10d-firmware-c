/* @k10d FUN_10453606 @ 0x10453606
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10453606(uint32_t param_1,uint32_t param_2)

{
  DAT_40030007 = (char)((uint)param_2 >> 8);
  DAT_40030008 = (char)param_2;
  return;
}
