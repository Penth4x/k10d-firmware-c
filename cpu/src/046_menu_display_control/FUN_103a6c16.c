/* @k10d FUN_103a6c16 @ 0x103a6c16
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 046_menu_display_control (address-natural: after register_menu_item_for_state 0x103a6b54)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103a6c16(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0x2050000) {
    uVar1 = 0x2050026;
  }
  else if (param_2 == 0x2050014) {
    uVar1 = 0x205002b;
  }
  return uVar1;
}
