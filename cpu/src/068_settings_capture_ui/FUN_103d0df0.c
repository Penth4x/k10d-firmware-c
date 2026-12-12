/* @k10d FUN_103d0df0 @ 0x103d0df0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 068_settings_capture_ui (address-natural: after call_single_helper_103d0dda 0x103d0dda)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103d0df0(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x18) = param_2;
  return;
}
