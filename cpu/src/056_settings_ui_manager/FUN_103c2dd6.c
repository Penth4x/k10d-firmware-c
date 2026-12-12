/* @k10d FUN_103c2dd6 @ 0x103c2dd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 056_settings_ui_manager (address-natural: after get_setting_option_pointer 0x103c2b0a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103c2dd6(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0;
  if (*(int *)(param_1 + 0x18) == 0x1080014) {
    *(uint8_t *)(param_1 + 0x21) = 0xf;
  }
  else if (*(int *)(param_1 + 0x18) == 0x108002f) {
    *(uint8_t *)(param_1 + 0x21) = 0x10;
  }
  return *(uint8_t *)(param_1 + 0x21);
}
