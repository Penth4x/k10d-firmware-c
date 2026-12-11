/* @k10d FUN_1042844c @ 0x1042844c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 107_settings_manager (address-natural: after get_field_by_flag_10428436 0x10428436)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_1042844c(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x34;
  if (param_2 != 0) {
    iVar1 = 0x36;
  }
  return *(uint16_t *)(iVar1 + param_1);
}
