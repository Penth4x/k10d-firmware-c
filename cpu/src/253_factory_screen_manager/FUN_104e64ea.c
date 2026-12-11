/* @k10d FUN_104e64ea @ 0x104e64ea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 68 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_string_to_struct_offset 0x104e64a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e64ea(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  if (*(uint *)(param_1 + 0x1c) < (uint)(*(int *)(param_1 + 0x20) + param_3)) {
    uVar3 = 0;
  }
  else {
    iVar2 = *(int *)(param_1 + 0x28);
    iVar1 = param_3;
    while (iVar1 != 0) {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + iVar2) = *(uint8_t *)(iVar1 + param_2);
    }
    *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + param_3;
    param_3 = *(int *)(param_1 + 0x20) + param_3;
    *(int *)(param_1 + 0x20) = param_3;
    uVar3 = 1;
    if (*(int *)(param_1 + 0x1c) != param_3) {
      uVar3 = 0;
    }
  }
  return uVar3;
}
