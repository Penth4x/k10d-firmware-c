/* @k10d FUN_1036cc00 @ 0x1036cc00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 020_settings_manager (address-natural: after dispatch_event_by_type_and_code_1036cb20 0x1036cb20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1036cc00(int param_1)

{
  if (*(int *)(param_1 + 0x244) == 0) {
    *(uint8_t *)(param_1 + 0x14) = 1;
  }
  return;
}
