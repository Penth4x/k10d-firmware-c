/* @k10d FUN_10510baa @ 0x10510baa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 170 bytes)
 * unit: 271_test_mode_manager (address-natural: after empty_stub_10510ba8 0x10510ba8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10510baa(int param_1)

{
  **(uint32_t **)(param_1 + 0x830) = 3;
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 4) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x830) + 8) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x830) + 10) = *(uint16_t *)(param_1 + 0x108);
  *(uint16_t *)(*(int *)(param_1 + 0x830) + 0xc) = *(uint16_t *)(param_1 + 0x108);
  *(uint16_t *)(*(int *)(param_1 + 0x830) + 0xe) = *(uint16_t *)(param_1 + 0x10a);
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 0x10) = *(uint32_t *)(param_1 + 0xac);
  *(uint16_t *)(*(int *)(param_1 + 0x830) + 0x14) = *(uint16_t *)(param_1 + 0x108);
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 0x18) = *(uint32_t *)(param_1 + 0xac);
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 0x1c) = 0x105d57e0/*ROM*/;
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 0x20) = 0x105d5860/*ROM*/;
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 0x24) = 0x105d5882/*ROM*/;
  return;
}
