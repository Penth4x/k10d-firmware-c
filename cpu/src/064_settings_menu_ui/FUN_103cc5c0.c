/* @k10d FUN_103cc5c0 @ 0x103cc5c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 064_settings_menu_ui (address-natural: after clear_byte_at_offset_0x27_103cc5a6 0x103cc5a6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103cc5c0(int param_1,int param_2)

{
  char cVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  if (param_2 == 0x106001c) {
    cVar1 = *(char *)(param_1 + 0x25);
    if (cVar1 == ';') {
      uVar2 = 0x1060010;
    }
    else if ((cVar1 == '<') || (cVar1 == 'e')) {
      uVar2 = 0x1060013;
    }
    else if (cVar1 == '=') {
      uVar2 = 0x1060019;
    }
    else if (cVar1 == 'd') {
      uVar2 = 0x1060016;
    }
    else if ((cVar1 == '\a') || (cVar1 == '\x1c')) {
      uVar2 = 0x1060019;
    }
    else {
      uVar2 = 0x1060010;
    }
  }
  return uVar2;
}
