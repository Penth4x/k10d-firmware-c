/* @k10d FUN_103cc630 @ 0x103cc630
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 064_settings_menu_ui (address-natural: after clear_byte_at_offset_0x27_103cc5a6 0x103cc5a6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103cc630(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x20) = param_2;
  return;
}
