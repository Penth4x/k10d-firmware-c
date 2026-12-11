/* @k10d FUN_10454386 @ 0x10454386
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10454290 0x10454290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454386(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_4000c104;
  DAT_4000c104 = uVar1 & 0xf000 | param_2 & 0xfff;
  return;
}
