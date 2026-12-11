/* @k10d FUN_104530a8 @ 0x104530a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
ushort FUN_104530a8(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_40030f24;
  return uVar1 & 0x7fff;
}
