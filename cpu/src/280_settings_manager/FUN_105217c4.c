/* @k10d FUN_105217c4 @ 0x105217c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 280_settings_manager (address-natural: after dispatch_virtual_method_on_two_objects 0x1052176a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_105217c4(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 3) {
    uVar1 = 5;
  }
  else if (param_2 == 5) {
    uVar1 = 6;
  }
  else {
    if (param_2 != 1) {
      return 0;
    }
    uVar1 = 1;
  }
  *(uint32_t *)(param_1 + 0x24) = uVar1;
  return 1;
}
