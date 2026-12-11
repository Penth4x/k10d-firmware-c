/* @k10d FUN_104ce65e @ 0x104ce65e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 237_menu_settings_manager (address-natural: after cls_105b9664_delete 0x104ce63c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104ce65e(int param_1)

{
  uint8_t uVar1;
  
  if (*(int *)(param_1 + 8) == 0) {
    uVar1 = *(uint8_t *)(param_1 + 0x24);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}
