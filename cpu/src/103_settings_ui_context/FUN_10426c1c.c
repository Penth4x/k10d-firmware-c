/* @k10d FUN_10426c1c @ 0x10426c1c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 103_settings_ui_context (address-natural: after get_setting_based_id 0x10426bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10426c1c(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x66;
  return 0x66;
}
