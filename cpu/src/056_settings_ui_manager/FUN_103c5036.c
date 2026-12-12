/* @k10d FUN_103c5036 @ 0x103c5036
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 056_settings_ui_manager (address-natural: after set_object_state_flag 0x103c4f50)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103c5036(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0;
  if (*(int *)(param_1 + 0x18) == 0x10a0017) {
    *(uint8_t *)(param_1 + 0x21) = 0x13;
  }
  else if (*(int *)(param_1 + 0x18) == 0x10a003a) {
    *(uint8_t *)(param_1 + 0x21) = 0x14;
  }
  return *(uint8_t *)(param_1 + 0x21);
}
