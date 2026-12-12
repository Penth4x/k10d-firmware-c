/* @k10d FUN_104244ce @ 0x104244ce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after init_five_message_slots 0x10424378)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104244ce(int param_1)

{
  return *(uint8_t *)(param_1 + 0x35);
}
