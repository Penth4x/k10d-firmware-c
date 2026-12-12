/* @k10d FUN_105113d6 @ 0x105113d6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 96 bytes)
 * unit: 271_test_mode_manager (address-natural: after populate_struct_from_source_offsets 0x1051129a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_105113d6(int param_1)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x2c) == '\0') {
    *(uint32_t *)(param_1 + 0x69c) = 0;
    if (*(char *)(param_1 + 0x2b) == '\0') {
      iVar1 = 0;
    }
    else {
      iVar1 = *(int *)(param_1 + 0x6a0);
    }
  }
  else {
    *(uint *)(param_1 + 0x69c) =
         *(int *)(param_1 + 0x69c) *
         ((uint)*(ushort *)(param_1 + 0x67a) - (uint)*(ushort *)(param_1 + 0x678));
    if (*(char *)(param_1 + 0x2b) == '\0') {
      iVar1 = *(int *)(param_1 + 0x69c);
    }
    else {
      iVar1 = *(int *)(param_1 + 0x6a0) + *(int *)(param_1 + 0x69c);
    }
  }
  *(int *)(param_1 + 0x698) = iVar1;
  return;
}
