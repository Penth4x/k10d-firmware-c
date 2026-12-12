/* @k10d FUN_10424c00 @ 0x10424c00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 099_settings_menu_ui (address-natural: after call_single_helper_10424bf2 0x10424bf2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10424c00(int param_1)

{
  char cVar1;
  uint32_t uVar2;
  
  cVar1 = *(char *)(param_1 + 0x21);
  if (((cVar1 == '\f') || (cVar1 == 'g')) || (cVar1 == '\b')) {
    uVar2 = 0x10e0009;
  }
  else if (cVar1 == 'h') {
    uVar2 = 0x10e000c;
  }
  else {
    uVar2 = 0x10e000f;
  }
  return uVar2;
}
