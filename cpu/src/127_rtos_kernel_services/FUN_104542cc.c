/* @k10d FUN_104542cc @ 0x104542cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10454290 0x10454290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104542cc(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_4000c102;
  DAT_4000c102 = uVar1 & 0xefff | (ushort)(param_2 == 0) << 0xc;
  return;
}
