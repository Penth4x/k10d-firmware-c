/* @k10d FUN_10365664 @ 0x10365664
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 003_ae_mode_state_manager (address-natural: after invoke_virtual_slot_9_on_two_members_1036562a 0x1036562a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10365664(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x14) == 0) {
    if (*(char *)(param_1 + 0x80) == '\0') {
      uVar1 = 0x305001d;
    }
    else {
      uVar1 = 0x3050011;
    }
  }
  else if (*(int *)(param_1 + 0x14) == 1) {
    uVar1 = 0x303000a;
  }
  return uVar1;
}
