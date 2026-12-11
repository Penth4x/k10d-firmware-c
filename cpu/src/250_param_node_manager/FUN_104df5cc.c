/* @k10d FUN_104df5cc @ 0x104df5cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 250_param_node_manager (address-natural: after decrement_and_signal_counter 0x104df594)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104df5cc(int *param_1,int param_2,int param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  if (param_3 == 0) {
    uVar2 = 0;
  }
  else {
    param_1[1] = param_3;
    param_3 = param_3 * 0x3c;
    iVar1 = *param_1;
    while (param_3 != 0) {
      param_3 = param_3 + -1;
      *(uint8_t *)(param_3 + iVar1) = *(uint8_t *)(param_3 + param_2);
    }
    uVar2 = 1;
  }
  return uVar2;
}
