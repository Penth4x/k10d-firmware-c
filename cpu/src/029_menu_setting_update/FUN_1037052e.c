/* @k10d FUN_1037052e @ 0x1037052e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 029_menu_setting_update (address-natural: after invoke_virtual_slot_9_on_two_members_103704f4 0x103704f4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1037052e(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x14) == 0) {
    if (*(char *)(param_1 + 0x74) == '\0') {
      uVar1 = 0x315000e;
    }
    else {
      uVar1 = 0x315000d;
    }
  }
  else if (*(int *)(param_1 + 0x14) == 1) {
    uVar1 = 0x314000a;
  }
  return uVar1;
}
