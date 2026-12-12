/* @k10d FUN_1050e9e0 @ 0x1050e9e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 271_test_mode_manager (address-natural: after dispatch_state_change_virtual 0x1050e986)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1050e9e0(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x38) = param_2;
  return;
}
