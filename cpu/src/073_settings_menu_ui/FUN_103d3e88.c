/* @k10d FUN_103d3e88 @ 0x103d3e88
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 073_settings_menu_ui (address-natural: after dispatch_two_payload_messages 0x103d3cc4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d3e88(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x51;
  return 0x51;
}
