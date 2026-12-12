/* @k10d FUN_10533b5a @ 0x10533b5a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot_three_10533aa2 0x10533aa2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10533b5a(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 2;
  if (param_2 != 0xa005) {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}
