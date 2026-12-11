/* @k10d FUN_10507948 @ 0x10507948
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 269_display_channel_manager (address-natural: after dispatch_event_by_type_105076d8 0x105076d8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10507948(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_2 < 2) {
    iVar1 = param_1 + 0x24 + param_2 * 0x34;
  }
  return iVar1 + 0x1c;
}
