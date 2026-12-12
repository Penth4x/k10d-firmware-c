/* @k10d FUN_10409ac2 @ 0x10409ac2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 091_settings_menu_ui (address-natural: after set_setting_from_ram_pair 0x10409a44)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_10409ac2(int param_1)

{
  int iVar1;
  uint8_t uVar2;
  
  *(uint8_t *)(param_1 + 0x21) = 0;
  iVar1 = *(int *)(param_1 + 0x18);
  if (((iVar1 == 0x183000f) || (iVar1 == 0x1830012)) || (iVar1 == 0x1830011)) {
    uVar2 = 0x2c;
  }
  else {
    uVar2 = 0x2d;
  }
  *(uint8_t *)(param_1 + 0x21) = uVar2;
  return *(uint8_t *)(param_1 + 0x21);
}
