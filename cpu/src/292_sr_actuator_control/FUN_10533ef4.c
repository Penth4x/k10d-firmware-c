/* @k10d FUN_10533ef4 @ 0x10533ef4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot5_or_init 0x10533e62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10533ef4(uint32_t param_1,int param_2)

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
