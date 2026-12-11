/* @k10d FUN_103bcb8c @ 0x103bcb8c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 054_settings_menu_manager (address-natural: after dispatch_mode_transition_103bc78e 0x103bc78e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103bcb8c(int param_1)

{
  *(uint8_t *)(param_1 + 0x35) = 0;
  if (*(int *)(param_1 + 0x1c) == 0x101000f) {
    *(uint8_t *)(param_1 + 0x35) = 1;
  }
  else if (*(int *)(param_1 + 0x1c) == 0x1010074) {
    *(uint8_t *)(param_1 + 0x35) = 2;
  }
  return *(uint8_t *)(param_1 + 0x35);
}
