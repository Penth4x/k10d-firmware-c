/* @k10d FUN_10533ed0 @ 0x10533ed0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot5_or_init 0x10533e62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10533ed0(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((param_2 == 0x14a) || (param_2 == 0x8769)) || (param_2 == 0x8825)) {
    uVar1 = 1;
  }
  return uVar1;
}
