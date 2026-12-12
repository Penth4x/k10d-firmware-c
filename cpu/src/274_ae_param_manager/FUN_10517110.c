/* @k10d FUN_10517110 @ 0x10517110
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 274_ae_param_manager (address-natural: after FUN_105170ec 0x105170ec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10517110(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0xffffffff;
  if (param_2 == 0x14a) {
    uVar1 = 0;
  }
  else if (param_2 == 0x8769) {
    uVar1 = 1;
  }
  else if (param_2 == 0x8825) {
    uVar1 = 3;
  }
  return uVar1;
}
