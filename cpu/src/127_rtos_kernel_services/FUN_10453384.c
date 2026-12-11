/* @k10d FUN_10453384 @ 0x10453384
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10453384(uint32_t param_1,int param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40030000;
  bVar1 = bVar1 & 0xf7;
  if (param_2 == 0) {
    bVar1 = bVar1 | 8;
  }
  DAT_40030000 = bVar1;
  return;
}
