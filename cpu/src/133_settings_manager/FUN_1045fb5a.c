/* @k10d FUN_1045fb5a @ 0x1045fb5a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 64 bytes)
 * unit: 133_settings_manager (address-natural: after read_pair_from_object 0x1045fb20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1045fb5a(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0) {
    uVar1 = 0;
    if ((*(char *)(param_1 + 5) != '\0') || (*(char *)(param_1 + 4) != '\0')) {
      uVar1 = 1;
    }
  }
  else if ((param_2 == 1) &&
          ((uVar1 = 0, *(char *)(param_1 + 7) != '\0' || (*(char *)(param_1 + 6) != '\0')))) {
    uVar1 = 1;
  }
  return uVar1;
}
