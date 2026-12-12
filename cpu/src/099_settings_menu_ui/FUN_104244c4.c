/* @k10d FUN_104244c4 @ 0x104244c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 099_settings_menu_ui (address-natural: after init_five_message_slots 0x10424378)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104244c4(int param_1)

{
  *(uint8_t *)(param_1 + 0x34) = 0x67;
  return 0x67;
}
