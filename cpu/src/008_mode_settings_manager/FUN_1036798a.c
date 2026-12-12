/* @k10d FUN_1036798a @ 0x1036798a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 008_mode_settings_manager (address-natural: after invoke_virtual_slot_11_on_subobject 0x1036796a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1036798a(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x14);
  uVar1 = 0;
  if (iVar2 == 0) {
    uVar1 = 0x3070009;
  }
  else if ((iVar2 == 1) || (iVar2 == 2)) {
    uVar1 = 0;
  }
  return uVar1;
}
