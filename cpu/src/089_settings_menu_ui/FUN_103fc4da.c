/* @k10d FUN_103fc4da @ 0x103fc4da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 089_settings_menu_ui (address-natural: after dispatch_event_with_vtable_call 0x103fc2dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103fc4da(int param_1)

{
  return *(uint8_t *)(param_1 + 0x32);
}
