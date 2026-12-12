/* @k10d FUN_103a2d44 @ 0x103a2d44
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 044_settings_menu_manager (address-natural: after initialize_exposure_state 0x103a2b7a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_103a2d44(int param_1)

{
  return *(char *)(param_1 + 0x118) == '\0';
}
