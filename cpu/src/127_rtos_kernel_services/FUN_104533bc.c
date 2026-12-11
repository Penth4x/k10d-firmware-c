/* @k10d FUN_104533bc @ 0x104533bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104533bc(uint32_t param_1,int param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40030000;
  bVar1 = bVar1 & 0xef;
  if (param_2 != 0) {
    bVar1 = bVar1 | 0x10;
  }
  DAT_40030000 = bVar1;
  return;
}
