/* @k10d FUN_1045396a @ 0x1045396a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_1045396a(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0008;
  return (int)(uVar1 & 0xf00) >> 8;
}
