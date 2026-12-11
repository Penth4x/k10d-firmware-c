/* @k10d FUN_10452eae @ 0x10452eae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10452eae(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40030f20;
  uVar1 = uVar1 & 0xc003;
  if (param_2 == 0) {
    DAT_40030f20 = uVar1;
  }
  else if (param_2 == 1) {
    DAT_40030f20 = uVar1 | 4;
  }
  else if (param_2 == 2) {
    DAT_40030f20 = uVar1 | 8;
  }
  else if (param_2 == 3) {
    DAT_40030f20 = uVar1 | 0xc;
  }
  return;
}
