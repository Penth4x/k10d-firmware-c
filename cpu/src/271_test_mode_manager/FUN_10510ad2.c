/* @k10d FUN_10510ad2 @ 0x10510ad2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 214 bytes)
 * unit: 271_test_mode_manager (address-natural: after telemetry_cluster_B_handler_0 0x1051074a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10510ad2(int param_1)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  
  if (*(int *)(param_1 + 0xa8) != 0) {
    *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x3c) = *(uint16_t *)(param_1 + 0x10c);
    *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x3e) = *(uint16_t *)(param_1 + 0x10e);
    iVar3 = *(int *)(param_1 + 0xa8);
    uVar1 = *(ushort *)(param_1 + 0x10c);
    uVar2 = *(ushort *)(param_1 + 0x10e);
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x40) = iVar3;
    iVar4 = (uint)uVar2 * (uint)uVar1 * 2;
    iVar3 = iVar3 + iVar4;
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x44) = iVar3;
    iVar3 = iVar3 + iVar4;
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x48) = iVar3;
    iVar3 = iVar3 + iVar4;
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x4c) = iVar3;
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x50) = iVar4 + iVar3;
    uVar1 = *(ushort *)(param_1 + 0x10c);
    uVar2 = *(ushort *)(param_1 + 0x10e);
    iVar3 = *(int *)(param_1 + 0xa8) + (uint)uVar2 * 10 * (uint)uVar1;
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x54) = iVar3;
    *(uint *)(*(int *)(param_1 + 0x7f8) + 0x58) = (uint)uVar2 * (uint)uVar1 * 4 + iVar3;
    *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x5c) = 0x1000;
  }
  return;
}
