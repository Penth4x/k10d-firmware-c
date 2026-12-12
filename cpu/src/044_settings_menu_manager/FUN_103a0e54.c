/* @k10d FUN_103a0e54 @ 0x103a0e54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 044_settings_menu_manager (address-natural: after initialize_menu_item_context_103a0d50 0x103a0d50)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_103a0e54(int param_1)

{
  return *(char *)(param_1 + 0x41) == '\0';
}
