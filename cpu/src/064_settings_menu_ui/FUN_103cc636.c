/* @k10d FUN_103cc636 @ 0x103cc636
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 064_settings_menu_ui (address-natural: after clear_byte_at_offset_0x27_103cc5a6 0x103cc5a6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103cc636(int param_1)

{
  *(uint8_t *)(param_1 + 0x25) = 0;
  if (*(int *)(param_1 + 0x1c) == 0x1060010) {
    *(uint8_t *)(param_1 + 0x25) = 0xb;
  }
  else if (*(int *)(param_1 + 0x1c) == 0x1060019) {
    *(uint8_t *)(param_1 + 0x25) = 0xc;
  }
  return *(uint8_t *)(param_1 + 0x25);
}
