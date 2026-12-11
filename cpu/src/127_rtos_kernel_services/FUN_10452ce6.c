/* @k10d FUN_10452ce6 @ 0x10452ce6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10452ce6(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40030f00;
  uVar1 = uVar1 & 0xc3cd;
  if (param_2 == 0) {
    DAT_40030f00 = uVar1;
  }
  else if (param_2 == 1) {
    DAT_40030f00 = uVar1 | 0x10;
  }
  else if (param_2 == 2) {
    DAT_40030f00 = uVar1 | 0x20;
  }
  else if (param_2 == 3) {
    DAT_40030f00 = uVar1 | 0x30;
  }
  return;
}
