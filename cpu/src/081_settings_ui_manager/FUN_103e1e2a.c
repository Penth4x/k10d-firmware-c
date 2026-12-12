/* @k10d FUN_103e1e2a @ 0x103e1e2a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 081_settings_ui_manager (address-natural: after set_setting_from_ram_byte_103e1cfc 0x103e1cfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_103e1e2a(int param_1)

{
  int iVar1;
  uint8_t uVar2;
  
  iVar1 = *(int *)(param_1 + 0x18);
  if (((iVar1 == 0x182000f) || (iVar1 == 0x1820012)) || (iVar1 == 0x1820011)) {
    uVar2 = 0x2a;
  }
  else {
    uVar2 = 0x2b;
  }
  *(uint8_t *)(param_1 + 0x21) = uVar2;
  return *(uint8_t *)(param_1 + 0x21);
}
