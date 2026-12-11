/* @k10d FUN_104288bc @ 0x104288bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 107_settings_manager (address-natural: after copy_structured_field_array 0x1042873e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_104288bc(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (param_3 == 0) {
    iVar1 = 0x50;
  }
  else if (param_3 == 1) {
    iVar1 = 0x68;
  }
  else {
    iVar1 = 0x80;
    if (param_3 != 2) {
      iVar1 = 0x38;
    }
  }
  return iVar1 + param_1 + param_2 * 8;
}
