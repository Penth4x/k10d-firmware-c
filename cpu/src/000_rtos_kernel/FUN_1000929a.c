/* @k10d FUN_1000929a @ 0x1000929a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 86 bytes)
 * unit: 000_rtos_kernel (address-natural: after copy_0x28c3_bytes_to_low_memory 0x10008134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x100092c2) overlaps instruction at (ram,0x100092c0)
    */

void FUN_1000929a(ushort param_1,int param_2,uint32_t param_3)

{
  short sVar1;
  
  sVar1 = 0;
  for (; 9 < param_1; param_1 = param_1 - 10) {
    sVar1 = sVar1 + 1;
  }
  if ((param_2 != 0) || (sVar1 != 0)) {
    (*(code *)0x80000cbc/*SDRAM*/)(sVar1 + 0x30,param_3,0xffff);
  }
  (*(code *)0x80000cbc/*SDRAM*/)(param_1 + 0x30,param_3,0xffff);
  return;
}
