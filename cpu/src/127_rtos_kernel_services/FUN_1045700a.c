/* @k10d FUN_1045700a @ 0x1045700a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10456f82 0x10456f82)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045700a(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40090002/*RTC*/;
  uVar1 = uVar1 & 0xc000;
  if (param_2 == 0) {
    uVar1 = uVar1 | 1;
  }
  DAT_40090002/*RTC*/ = uVar1;
  return;
}
