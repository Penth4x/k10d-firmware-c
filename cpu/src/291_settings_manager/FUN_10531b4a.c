/* @k10d FUN_10531b4a @ 0x10531b4a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 82 bytes)
 * unit: 291_settings_manager (address-natural: after store_two_values_and_call_helper 0x10531b22)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10531b4a(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x10) != 0) {
    iVar2 = *(int *)(*(int *)(param_1 + 0x10) + 0x1b0);
    *(int *)(param_1 + 0x14) = iVar2;
    if (iVar2 != 0) {
      *(uint32_t *)(param_1 + 0x18) = *(uint32_t *)(iVar2 + 0x4c4);
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x14) + 0x164;
      *(uint32_t *)(param_1 + 0x20) = 0xffffffff;
    }
    uVar1 = 0;
    if ((*(int *)(param_1 + 0x14) != 0) && (*(int *)(param_1 + 0x18) != 0)) {
      uVar1 = 1;
    }
  }
  return uVar1;
}
