/* @k10d FUN_10454d66 @ 0x10454d66
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454d66(int *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x110) & 0xeeff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x1000;
  }
  *(ushort *)(*param_1 + 0x110) = uVar1;
  return;
}
