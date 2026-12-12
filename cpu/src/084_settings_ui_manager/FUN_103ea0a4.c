/* @k10d FUN_103ea0a4 @ 0x103ea0a4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 084_settings_ui_manager (address-natural: after store_event_and_apply_setting 0x103ea000)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103ea0a4(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x31;
  return 0x31;
}
