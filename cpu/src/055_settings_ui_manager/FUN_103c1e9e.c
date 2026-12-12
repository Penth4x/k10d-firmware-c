/* @k10d FUN_103c1e9e @ 0x103c1e9e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 60 bytes)
 * unit: 055_settings_ui_manager (address-natural: after set_menu_item_state_pair 0x103c1dc2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103c1e9e(int param_1)

{
  int iVar1;
  uint8_t uVar2;
  
  *(uint8_t *)(param_1 + 0x21) = 0;
  iVar1 = *(int *)(param_1 + 0x18);
  if (iVar1 == 0x107000e) {
    uVar2 = 0xd;
  }
  else if (iVar1 == 0x107001a) {
    uVar2 = 0x3f;
  }
  else {
    if (iVar1 != 0x1070039) goto LAB_103c1ed4;
    uVar2 = 0xe;
  }
  *(uint8_t *)(param_1 + 0x21) = uVar2;
LAB_103c1ed4:
  return *(uint8_t *)(param_1 + 0x21);
}
