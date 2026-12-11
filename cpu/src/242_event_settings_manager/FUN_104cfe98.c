/* @k10d FUN_104cfe98 @ 0x104cfe98
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 242_event_settings_manager (address-natural: after invoke_virtual_slot_two_on_four_members_104cfe20 0x104cfe20)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104cfe98(int param_1,int param_2)

{
  return *(uint32_t *)(param_1 + 4 + param_2 * 4);
}
