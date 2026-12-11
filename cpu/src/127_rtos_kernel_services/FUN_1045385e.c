/* @k10d FUN_1045385e @ 0x1045385e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045385e(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0002;
  uVar1 = uVar1 & 0xc003;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x100;
  }
  DAT_400e0002 = uVar1;
  return;
}
