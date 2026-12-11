/* @k10d FUN_104531a2 @ 0x104531a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104531a2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = (*(volatile uint32_t *)0x40030400);
  uVar1 = uVar1 & 0xe83f;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x1000;
  }
  (*(volatile uint32_t *)0x40030400) = uVar1;
  return;
}
