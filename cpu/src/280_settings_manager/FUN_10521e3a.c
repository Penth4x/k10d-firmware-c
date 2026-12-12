/* @k10d FUN_10521e3a @ 0x10521e3a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 280_settings_manager (address-natural: after reset_state_and_invoke_virtual_10521e08 0x10521e08)
 * purpose:
 *   Reached from the candidate only through 5 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10521e3a(int *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
    if (*param_1 != param_2) {
      uVar1 = 0;
    }
  }
  return uVar1;
}
