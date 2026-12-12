/* @k10d FUN_10424c3c @ 0x10424c3c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 099_settings_menu_ui (address-natural: after call_single_helper_10424bf2 0x10424bf2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_10424c3c(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0;
  if (*(int *)(param_1 + 0x18) == 0x10e0009) {
    *(uint8_t *)(param_1 + 0x21) = 0x1c;
  }
  else if (*(int *)(param_1 + 0x18) == 0x10e000f) {
    *(uint8_t *)(param_1 + 0x21) = 0x1d;
  }
  return *(uint8_t *)(param_1 + 0x21);
}
