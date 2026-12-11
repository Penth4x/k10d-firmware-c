/* @k10d FUN_104546c0 @ 0x104546c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 104 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104546c0(int *param_1,int param_2,int param_3,int param_4,char param_5)

{
  ushort uStack_a;
  
  uStack_a = (ushort)(param_2 != 0);
  if (param_3 != 0) {
    uStack_a = uStack_a | 4;
  }
  if (param_4 != 0) {
    uStack_a = uStack_a | 0x1840;
  }
  if (param_5 != '\0') {
    uStack_a = uStack_a | 0x10;
  }
  *(ushort *)(*param_1 + 2) = *(ushort *)(*param_1 + 2) & 0xe700 | uStack_a;
  return;
}
