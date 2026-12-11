/* @k10d FUN_10453fa2 @ 0x10453fa2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10453fa2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  uVar1 = uVar1 & 0x37ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  DAT_4000c014 = uVar1;
  return;
}
