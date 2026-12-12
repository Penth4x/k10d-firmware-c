/* @k10d FUN_1040b6a8 @ 0x1040b6a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 094_settings_menu (address-natural: after dispatch_event_by_type_and_code_1040b634 0x1040b634)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1040b6a8(int param_1)

{
  *(uint8_t *)(param_1 + 0x14) = 1;
  return;
}
