/* @k10d FUN_103c5068 @ 0x103c5068
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 056_settings_ui_manager (address-natural: after set_object_state_flag 0x103c4f50)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103c5068(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}
