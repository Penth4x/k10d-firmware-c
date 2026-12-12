/* @k10d FUN_103fc4d0 @ 0x103fc4d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 089_settings_menu_ui (address-natural: after dispatch_event_with_vtable_call 0x103fc2dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103fc4d0(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x37;
  return 0x37;
}
