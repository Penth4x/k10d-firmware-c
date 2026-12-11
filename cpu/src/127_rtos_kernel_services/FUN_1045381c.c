/* @k10d FUN_1045381c @ 0x1045381c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045381c(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0002;
  DAT_400e0002 = uVar1 & 0x103 | param_2 << 0xe;
  return;
}
