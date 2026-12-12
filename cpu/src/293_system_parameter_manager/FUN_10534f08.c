/* @k10d FUN_10534f08 @ 0x10534f08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 293_system_parameter_manager (address-natural: after apply_sysparam_override 0x10534e7e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10534f08(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = *(uint32_t *)(param_1 + 0x3c);
  *(uint32_t *)(param_1 + 0x3c) = 0;
  return uVar1;
}
