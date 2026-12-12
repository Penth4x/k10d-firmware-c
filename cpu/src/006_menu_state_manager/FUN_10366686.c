/* @k10d FUN_10366686 @ 0x10366686
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 006_menu_state_manager (address-natural: after invoke_virtual_slot_9_on_subobject_10366666 0x10366666)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10366686(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*(int *)(param_1 + 0x1c) != 0) && (*(int *)(param_1 + 0x1c) == 1)) {
    uVar1 = 0x3060032;
  }
  return uVar1;
}
