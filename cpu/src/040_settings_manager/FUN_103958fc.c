/* @k10d FUN_103958fc @ 0x103958fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 040_settings_manager (address-natural: after dispatch_event_by_type_10395858 0x10395858)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103958fc(int param_1,int *param_2)

{
  if (*param_2 == 5) {
    *(uint8_t *)(param_1 + 0x3d) = 1;
  }
  return;
}
