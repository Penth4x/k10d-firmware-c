/* @k10d FUN_1045616c @ 0x1045616c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045616c(int *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x2e) & 0xf00;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x10;
  }
  *(ushort *)(*param_1 + 0x2e) = uVar1;
  return;
}
