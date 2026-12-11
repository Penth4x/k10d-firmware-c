/* @k10d FUN_105119dc @ 0x105119dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 271_test_mode_manager (address-natural: after call_writer_with_context_and_arg 0x10511868)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_105119dc(int param_1)

{
  **(uint32_t **)(param_1 + 0x83c) = *(uint32_t *)(param_1 + 0x84);
  *(uint16_t *)(*(int *)(param_1 + 0x83c) + 4) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x83c) + 6) = *(uint16_t *)(param_1 + 0x100);
  *(uint *)(*(int *)(param_1 + 0x83c) + 8) = (uint)*(ushort *)(param_1 + 0xfc);
  *(uint8_t *)(*(int *)(param_1 + 0x83c) + 0xc) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x83c) + 0xd) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x83c) + 0xe) = 1;
  return;
}
