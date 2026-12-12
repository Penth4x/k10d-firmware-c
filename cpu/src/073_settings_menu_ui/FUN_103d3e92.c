/* @k10d FUN_103d3e92 @ 0x103d3e92
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 073_settings_menu_ui (address-natural: after dispatch_two_payload_messages 0x103d3cc4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103d3e92(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}
