/* @k10d FUN_105170ec @ 0x105170ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 274_ae_param_manager (address-natural: after dispatch_param_by_range 0x1051707a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_105170ec(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((param_2 == 0x14a) || (param_2 == 0x8769)) || (param_2 == 0x8825)) {
    uVar1 = 1;
  }
  return uVar1;
}
