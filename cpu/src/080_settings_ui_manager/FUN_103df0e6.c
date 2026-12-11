/* @k10d FUN_103df0e6 @ 0x103df0e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 190 bytes)
 * unit: 080_settings_ui_manager (address-natural: after get_mode_specific_setting_id_103df032 0x103df032)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103df0e6(int param_1,int param_2)

{
  uint8_t uVar1;
  
  *(int *)(param_1 + 0x18) = param_2;
  if (param_2 == 0x190000b) {
    uVar1 = 0;
  }
  else if (param_2 == 0x190000f) {
    uVar1 = 1;
  }
  else if (param_2 == 0x1900013) {
    uVar1 = 2;
  }
  else if (param_2 == 0x1900017) {
    uVar1 = 3;
  }
  else if (param_2 == 0x190001b) {
    uVar1 = 4;
  }
  else if (param_2 == 0x190001f) {
    uVar1 = 5;
  }
  else if (param_2 == 0x1900023) {
    uVar1 = 6;
  }
  else if (param_2 == 0x1900027) {
    uVar1 = 7;
  }
  else if (param_2 == 0x190002b) {
    uVar1 = 8;
  }
  else if (param_2 == 0x190002f) {
    uVar1 = 10;
  }
  else if (param_2 == 0x1900033) {
    uVar1 = 0xb;
  }
  else if (param_2 == 0x1900037) {
    uVar1 = 0xc;
  }
  else {
    if (param_2 != 0x190003b) {
      return;
    }
    uVar1 = 0xd;
  }
  *(uint8_t *)(param_1 + 0x20) = uVar1;
  return;
}
