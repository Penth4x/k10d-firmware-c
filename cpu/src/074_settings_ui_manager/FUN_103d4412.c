/* @k10d FUN_103d4412 @ 0x103d4412
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 074_settings_ui_manager (address-natural: after FUN_103d440c 0x103d440c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d4412(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x3f;
  return 0x3f;
}
