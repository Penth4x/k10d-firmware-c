/* @k10d FUN_10425ef8 @ 0x10425ef8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 100_settings_ui_manager (address-natural: after call_single_helper_10425eea 0x10425eea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10425ef8(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0x1c00042) {
    uVar1 = 0x1c00005;
  }
  else if (param_2 == 0x1c00005) {
    uVar1 = 0x1c00008;
  }
  return uVar1;
}
