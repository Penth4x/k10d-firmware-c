/* @k10d FUN_1045318c @ 0x1045318c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_1045318c(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = (*(volatile uint32_t *)0x40030400);
  return (uVar1 & 0x2000) != 0;
}
