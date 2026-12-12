/* @k10d FUN_103714da @ 0x103714da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 031_menu_state_manager (address-natural: after invoke_virtual_slot_9_on_subobject_103714ba 0x103714ba)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103714da(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(*(uint32_t *)(param_1 + 0x18)) {
  case 2:
    uVar1 = 0x3160012;
    break;
  case 3:
    uVar1 = 0x3160056;
  }
  return uVar1;
}
