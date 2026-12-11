/* @k10d FUN_104537f0 @ 0x104537f0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104537f0(uint32_t param_1,int param_2)

{
  uint16_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x8000;
  }
  DAT_400e0000 = uVar1;
  return;
}
