/* @k10d FUN_104568dc @ 0x104568dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104568dc(int *param_1,int param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)(*param_1 + 0x40) & 0xff7d;
  uVar2 = uVar1 | 0x800;
  if (param_2 == 0) {
    uVar2 = uVar1 | 0x880;
  }
  *(ushort *)(*param_1 + 0x40) = uVar2;
  return;
}
