/* @k10d FUN_104534a8 @ 0x104534a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104534a8(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    (*(volatile uint8_t *)0x40030001) = 0;
  }
  else {
    (*(volatile uint8_t *)0x40030001) = 0x80;
  }
  return;
}
