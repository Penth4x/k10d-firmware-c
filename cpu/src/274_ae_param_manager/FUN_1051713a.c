/* @k10d FUN_1051713a @ 0x1051713a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 274_ae_param_manager (address-natural: after FUN_105170ec 0x105170ec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1051713a(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0x14a) {
    iVar1 = 4;
  }
  else if (param_2 == 0x8769) {
    iVar1 = 8;
  }
  else {
    if (param_2 != 0x8825) {
      return 0;
    }
    iVar1 = 0xc;
  }
  return *(uint32_t *)(iVar1 + param_1);
}
