/* @k10d FUN_10456cc8 @ 0x10456cc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10456cc8(int *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x20) & 0x31c0;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  *(ushort *)(*param_1 + 0x20) = uVar1;
  return;
}
