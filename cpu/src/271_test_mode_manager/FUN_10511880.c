/* @k10d FUN_10511880 @ 0x10511880
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 271_test_mode_manager (address-natural: after call_writer_with_context_and_arg 0x10511868)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10511880(int param_1)

{
  *(uint16_t *)(*(int *)(param_1 + 0x828) + 0x34) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x828) + 0x36) = *(uint16_t *)(param_1 + 0x100);
  *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x38) = *(uint32_t *)(param_1 + 0x84);
  *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x3c) = *(uint32_t *)(param_1 + 0xec);
  *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x40) = *(uint32_t *)(param_1 + 0x104);
  *(uint8_t *)(*(int *)(param_1 + 0x828) + 0x50) = 0;
  return;
}
