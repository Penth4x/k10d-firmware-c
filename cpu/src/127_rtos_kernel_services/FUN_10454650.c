/* @k10d FUN_10454650 @ 0x10454650
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454650(int *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 2) & 0xf7ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x800;
  }
  *(ushort *)(*param_1 + 2) = uVar1;
  return;
}
