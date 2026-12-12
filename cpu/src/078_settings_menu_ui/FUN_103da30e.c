/* @k10d FUN_103da30e @ 0x103da30e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 078_settings_menu_ui (address-natural: after send_two_object_update_messages 0x103da140)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103da30e(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}
