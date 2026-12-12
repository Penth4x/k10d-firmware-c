/* @k10d FUN_103ea0ae @ 0x103ea0ae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 084_settings_ui_manager (address-natural: after store_event_and_apply_setting 0x103ea000)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103ea0ae(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}
