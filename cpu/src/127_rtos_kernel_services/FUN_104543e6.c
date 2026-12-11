/* @k10d FUN_104543e6 @ 0x104543e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 86 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10454290 0x10454290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104543e6(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)

{
  ushort uVar1;
  
  uVar1 = DAT_4000c108;
  DAT_4000c108 = uVar1 & 0xff3f | (param_2 & 3) << 6;
  uVar1 = DAT_4000c108;
  DAT_4000c108 = uVar1 & 0xffcf | (param_3 & 3) << 4;
  uVar1 = DAT_4000c108;
  DAT_4000c108 = uVar1 & 0xfff3 | (param_4 & 3) << 2;
  uVar1 = DAT_4000c108;
  DAT_4000c108 = uVar1 & 0xfffc | param_5 & 3;
  return;
}
