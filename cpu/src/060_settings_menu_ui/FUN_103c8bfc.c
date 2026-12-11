/* @k10d FUN_103c8bfc @ 0x103c8bfc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 060_settings_menu_ui (address-natural: after select_char_based_offset 0x103c8a08)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103c8bfc(int param_1)

{
  *(uint8_t *)(param_1 + 0x25) = 0;
  if (*(int *)(param_1 + 0x1c) == 0x1040010) {
    *(uint8_t *)(param_1 + 0x25) = 7;
  }
  else if (*(int *)(param_1 + 0x1c) == 0x1040028) {
    *(uint8_t *)(param_1 + 0x25) = 8;
  }
  return *(uint8_t *)(param_1 + 0x25);
}
