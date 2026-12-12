/* @k10d FUN_10511686 @ 0x10511686
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 271_test_mode_manager (address-natural: after populate_mode_config_struct 0x10511436)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10511686(int param_1)

{
  uint32_t uVar1;
  
  *(uint32_t *)(param_1 + 0x6a0) = 0;
  if (*(char *)(param_1 + 0x2a) == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 0x69c);
  }
  *(uint32_t *)(param_1 + 0x698) = uVar1;
  return;
}
