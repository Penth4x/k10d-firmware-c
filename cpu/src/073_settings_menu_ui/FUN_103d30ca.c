/* @k10d FUN_103d30ca @ 0x103d30ca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 073_settings_menu_ui (address-natural: after query_two_state_index 0x103d3064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d30ca(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x50;
  return 0x50;
}
