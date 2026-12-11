/* @k10d FUN_10453698 @ 0x10453698
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10453698(uint32_t param_1,int param_2)

{
  if (param_2 == 1) {
    DAT_40030012 = 1;
  }
  else if (param_2 == 2) {
    DAT_40030012 = 2;
  }
  else {
    DAT_40030012 = 1;
  }
  return;
}
