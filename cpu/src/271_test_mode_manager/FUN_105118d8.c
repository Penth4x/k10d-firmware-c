/* @k10d FUN_105118d8 @ 0x105118d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 172 bytes)
 * unit: 271_test_mode_manager (address-natural: after call_writer_with_context_and_arg 0x10511868)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_105118d8(int param_1)

{
  if (*(int *)(*(int *)(param_1 + 0x828) + 0x48) == 1) {
    *(uint8_t *)(param_1 + 0x28) = 0;
  }
  else {
    *(uint32_t *)(param_1 + 0x144) = *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x44);
  }
  *(uint8_t *)(param_1 + 0x30) = 1;
  if (*(char *)(param_1 + 0x28) != '\0') {
    if (*(int *)(param_1 + 0x140) == 0) {
      *(int *)(param_1 + 0x6a0) =
           *(int *)(param_1 + 0x85c) + *(int *)(param_1 + 0x144) +
           *(int *)(param_1 + 0x864) + *(int *)(param_1 + 0x878);
    }
    else {
      *(int *)(param_1 + 0x6a0) =
           *(int *)(param_1 + 0x13c) + *(int *)(param_1 + 0x144) +
           *(int *)(param_1 + 0x140) + *(int *)(param_1 + 0x878);
    }
  }
  *(uint32_t *)(param_1 + 0x698) = 0;
  if (*(char *)(param_1 + 0x2a) != '\0') {
    *(int *)(param_1 + 0x698) = *(int *)(param_1 + 0x698) + *(int *)(param_1 + 0x69c);
  }
  if (*(char *)(param_1 + 0x2b) != '\0') {
    *(int *)(param_1 + 0x698) = *(int *)(param_1 + 0x698) + *(int *)(param_1 + 0x6a0);
  }
  return;
}
