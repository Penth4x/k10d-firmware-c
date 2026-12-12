/* @k10d FUN_1039542e @ 0x1039542e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 040_settings_manager (address-natural: after dispatch_object_event_by_type_103953c6 0x103953c6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1039542e(int param_1,int *param_2)

{
  if (*param_2 == 1) {
    *(int *)(param_1 + 0x78) = param_2[1];
  }
  return;
}
