/* @k10d FUN_10510c54 @ 0x10510c54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 271_test_mode_manager (address-natural: after empty_stub_10510ba8 0x10510ba8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10510c54(int param_1,uint32_t param_2)

{
  **(uint32_t **)(param_1 + 0x834) = param_2;
  *(uint32_t *)(*(int *)(param_1 + 0x834) + 4) = 0;
  *(int *)(*(int *)(param_1 + 0x834) + 8) = param_1 + 0x6cc;
  return;
}
