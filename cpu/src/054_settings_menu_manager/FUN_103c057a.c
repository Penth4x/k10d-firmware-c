/* @k10d FUN_103c057a @ 0x103c057a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 054_settings_menu_manager (address-natural: after dispatch_virtual_slot_two_sequence 0x103c0284)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103c057a(int param_1)

{
  return *(uint8_t *)(param_1 + 0x33);
}
