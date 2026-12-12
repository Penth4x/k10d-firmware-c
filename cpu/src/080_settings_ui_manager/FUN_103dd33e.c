/* @k10d FUN_103dd33e @ 0x103dd33e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 080_settings_ui_manager (address-natural: after empty_stub_103dd33c 0x103dd33c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103dd33e(int param_1,int param_2,int param_3)

{
  *(int *)(param_1 + 0x14) = param_3;
  if ((param_2 == 0x1950062) && ((param_3 == 0x11 || (param_3 == 0xe)))) {
    *(uint8_t *)(param_1 + 0x23) = *(uint8_t *)(param_1 + 0x20);
  }
  return;
}
