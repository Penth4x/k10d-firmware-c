/* @k10d FUN_1045342e @ 0x1045342e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045342e(uint32_t param_1,int param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40030000;
  bVar1 = bVar1 & 0x7f;
  if (param_2 != 0) {
    bVar1 = bVar1 | 0x80;
  }
  DAT_40030000 = bVar1;
  return;
}
