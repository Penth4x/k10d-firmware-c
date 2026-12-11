/* @k10d FUN_104283aa @ 0x104283aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 107_settings_manager (address-natural: after store_value_at_offset_10428394 0x10428394)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104283aa(int param_1,uint16_t param_2,int param_3)

{
  int iVar1;
  
  iVar1 = 0x34;
  if (param_3 != 0) {
    iVar1 = 0x36;
  }
  *(uint16_t *)(iVar1 + param_1) = param_2;
  return;
}
