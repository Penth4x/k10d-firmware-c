/* @k10d FUN_103ebbb6 @ 0x103ebbb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 084_settings_ui_manager (address-natural: after get_setting_pointer_by_index 0x103ebb08)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103ebbb6(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x57;
  return 0x57;
}
