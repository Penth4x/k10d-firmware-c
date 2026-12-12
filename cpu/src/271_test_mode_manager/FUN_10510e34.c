/* @k10d FUN_10510e34 @ 0x10510e34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 322 bytes)
 * unit: 271_test_mode_manager (address-natural: after init_subobject_with_pointers 0x10510c76)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10510e34(int param_1)

{
  *(uint32_t *)(param_1 + 0x134) = *(uint32_t *)(param_1 + 0x780);
  *(uint32_t *)(param_1 + 0x138) = *(uint32_t *)(param_1 + 0x79c);
  *(uint32_t *)(param_1 + 0x13c) = *(uint32_t *)(param_1 + 0x7b8);
  *(uint32_t *)(param_1 + 0x140) = *(uint32_t *)(param_1 + 0x7d4);
  if (*(char *)(param_1 + 0x2c) == '\0') {
    if (*(char *)(param_1 + 0x695) == '\0') {
      *(int *)(param_1 + 0x69c) =
           *(int *)(param_1 + 0x134) + *(int *)(param_1 + 0x874) + *(int *)(param_1 + 0x13c);
    }
    else {
      *(int *)(param_1 + 0x69c) =
           *(int *)(param_1 + 0x134) + *(int *)(param_1 + 0x870) + *(int *)(param_1 + 0x13c);
    }
    if (*(char *)(param_1 + 0x694) == '\0') {
      if ((*(char *)(param_1 + 0x30) == '\0') || (*(char *)(param_1 + 0x28) == '\0')) {
        *(int *)(param_1 + 0x6a0) =
             *(int *)(param_1 + 0x13c) + *(int *)(param_1 + 0x104) +
             *(int *)(param_1 + 0x140) + *(int *)(param_1 + 0x878);
      }
      else {
        *(int *)(param_1 + 0x6a0) =
             *(int *)(param_1 + 0x13c) + *(int *)(param_1 + 0x144) +
             *(int *)(param_1 + 0x140) + *(int *)(param_1 + 0x878);
      }
    }
    else {
      *(int *)(param_1 + 0x6a0) =
           *(int *)(param_1 + 0x86c) + *(int *)(param_1 + 0x104) +
           *(int *)(param_1 + 0x140) + *(int *)(param_1 + 0x87c);
    }
    *(uint32_t *)(param_1 + 0x698) = 0;
    if (*(char *)(param_1 + 0x2a) != '\0') {
      *(int *)(param_1 + 0x698) = *(int *)(param_1 + 0x698) + *(int *)(param_1 + 0x69c);
    }
    if (*(char *)(param_1 + 0x2b) != '\0') {
      *(int *)(param_1 + 0x698) = *(int *)(param_1 + 0x698) + *(int *)(param_1 + 0x6a0);
    }
  }
  return;
}
