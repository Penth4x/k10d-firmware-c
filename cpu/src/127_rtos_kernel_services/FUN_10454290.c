/* @k10d FUN_10454290 @ 0x10454290
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454290(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_4000c100;
  DAT_4000c100 = uVar1 & 0xfffe | (ushort)(param_2 != 0);
  return;
}
