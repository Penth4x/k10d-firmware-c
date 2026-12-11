/* @k10d FUN_10526428 @ 0x10526428
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 102 bytes)
 * unit: 283_display_state_alloc (address-natural: after cls_105f91c0_delete_5 0x105263be)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10526428(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t *puVar3;
  
  iVar2 = 3;
  iVar1 = 0;
  param_1 = param_1 + 8;
  do {
    puVar3 = (uint32_t *)(param_1 + iVar1);
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    puVar3[3] = 0;
    puVar3 = (uint32_t *)(param_1 + iVar1 + 0x10);
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    puVar3[3] = 0;
    puVar3 = (uint32_t *)(param_1 + iVar1 + 0x20);
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    puVar3[3] = 0;
    puVar3 = (uint32_t *)(param_1 + iVar1 + 0x30);
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    iVar1 = iVar1 + 0x40;
    iVar2 = iVar2 + -1;
    puVar3[3] = 0;
  } while (-1 < iVar2);
  return;
}
