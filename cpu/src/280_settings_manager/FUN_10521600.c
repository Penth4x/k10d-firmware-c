/* @k10d FUN_10521600 @ 0x10521600
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 280_settings_manager (address-natural: after dispatch_state_transition_105215ae 0x105215ae)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10521600(int param_1)

{
  *(uint32_t *)(param_1 + 0x10) = 0;
  return;
}
