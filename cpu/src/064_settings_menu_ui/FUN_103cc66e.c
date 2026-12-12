/* @k10d FUN_103cc66e @ 0x103cc66e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 064_settings_menu_ui (address-natural: after clear_byte_at_offset_0x27_103cc5a6 0x103cc5a6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103cc66e(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x25) = param_2;
  return;
}
