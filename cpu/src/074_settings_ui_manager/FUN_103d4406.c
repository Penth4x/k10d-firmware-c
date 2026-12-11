/* @k10d FUN_103d4406 @ 0x103d4406
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 074_settings_ui_manager (address-natural: after call_single_helper_103d43de 0x103d43de)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103d4406(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x18) = param_2;
  return;
}
