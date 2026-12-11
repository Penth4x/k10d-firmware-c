/* @k10d FUN_10456fbe @ 0x10456fbe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10456f82 0x10456f82)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10456fbe(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40090002/*RTC*/;
  DAT_40090002/*RTC*/ = uVar1 & 1 | param_2 << 0xe;
  return;
}
