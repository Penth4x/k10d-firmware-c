/* @k10d FUN_10452d50 @ 0x10452d50
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10452d50(uint32_t param_x0)

{
  ushort uVar1;
  ushort uVar2;
  uint32_t uVar3;
  
  uVar1 = DAT_40030f00;
  uVar2 = uVar1 & 0x30;
  uVar3 = 0;
  if ((uVar1 & 0x30) == 0) {
    uVar3 = 0;
  }
  else if (uVar2 == 0x10) {
    uVar3 = 1;
  }
  else if (uVar2 == 0x20) {
    uVar3 = 2;
  }
  else if (uVar2 == 0x30) {
    uVar3 = 3;
  }
  return uVar3;
}
