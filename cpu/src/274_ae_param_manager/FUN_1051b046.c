/* @k10d FUN_1051b046 @ 0x1051b046
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 274_ae_param_manager (address-natural: after dispatch_on_mode_param 0x1051b024)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1051b046(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_2 == 0x8769) || (param_2 == 0x14a)) {
    uVar1 = 1;
  }
  return uVar1;
}
