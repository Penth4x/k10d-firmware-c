/* @k10d FUN_1045312e @ 0x1045312e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1045312e(uint32_t param_x0)

{
  ushort uVar1;
  uint32_t uVar2;
  
  uVar1 = (*(volatile uint32_t *)0x40030400);
  uVar2 = 0;
  if ((uVar1 & 0xc000) == 0x8000) {
    uVar2 = 0;
  }
  else if ((uVar1 & 0xc000) == 0xc000) {
    uVar2 = 1;
  }
  return uVar2;
}
