/* @k10d FUN_103d2ac2 @ 0x103d2ac2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 072_settings_ui_manager (address-natural: after send_pair_of_object_commands 0x103d28fe)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d2ac2(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x3c;
  return 0x3c;
}
