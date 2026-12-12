/* @k10d FUN_10510d86 @ 0x10510d86
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 174 bytes)
 * unit: 271_test_mode_manager (address-natural: after init_subobject_with_pointers 0x10510c76)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10510d86(int param_1)

{
  **(int **)(param_1 + 0x800) = param_1 + 0x6e8;
  *(int *)(*(int *)(param_1 + 0x800) + 4) = param_1 + 0x704;
  *(int *)(*(int *)(param_1 + 0x800) + 8) = param_1 + 0x720;
  *(int *)(*(int *)(param_1 + 0x800) + 0xc) = param_1 + 0x73c;
  *(int *)(*(int *)(param_1 + 0x800) + 0x10) = param_1 + 0x774;
  *(int *)(*(int *)(param_1 + 0x800) + 0x14) = param_1 + 0x790;
  *(int *)(*(int *)(param_1 + 0x800) + 0x18) = param_1 + 0x7ac;
  *(int *)(*(int *)(param_1 + 0x800) + 0x1c) = param_1 + 0x7c8;
  *(uint8_t *)(*(int *)(param_1 + 0x800) + 0x20) = *(uint8_t *)(param_1 + 0x2a);
  *(uint8_t *)(*(int *)(param_1 + 0x800) + 0x21) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x800) + 0x22) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x800) + 0x23) = *(uint8_t *)(param_1 + 0x2b);
  return;
}
