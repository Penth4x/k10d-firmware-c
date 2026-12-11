/* @k10d FUN_1053620a @ 0x1053620a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 293_system_parameter_manager (address-natural: after FUN_105361fc 0x105361fc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1053620a(int param_1,uint32_t param_2,uint8_t param_3)

{
  *(uint32_t *)(param_1 + 0x28) = param_2;
  *(uint8_t *)(param_1 + 0x2c) = param_3;
  return;
}
