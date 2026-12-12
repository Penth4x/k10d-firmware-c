/* @k10d FUN_1050ebde @ 0x1050ebde
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 271_test_mode_manager (address-natural: after FUN_1050eb78 0x1050eb78)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1050ebde(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x5c) = param_2;
  return;
}
