/* @k10d FUN_103d43ec @ 0x103d43ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 074_settings_ui_manager (address-natural: after call_single_helper_103d43de 0x103d43de)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d43ec(int param_1)

{
  uint32_t uVar1;
  
  if (*(char *)(param_1 + 0x21) == '?') {
    uVar1 = 0x196000f;
  }
  else {
    uVar1 = 0x196000b;
  }
  return uVar1;
}
