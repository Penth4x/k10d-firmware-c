/* @k10d FUN_10533b7e @ 0x10533b7e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 292_sr_actuator_control (address-natural: after handle_message_0xa005_10533b6a 0x10533b6a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10533b7e(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0xa005) {
    uVar1 = *(uint32_t *)(param_1 + 4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
