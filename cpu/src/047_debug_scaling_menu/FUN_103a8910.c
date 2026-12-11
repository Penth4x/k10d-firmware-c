/* @k10d FUN_103a8910 @ 0x103a8910
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 047_debug_scaling_menu (address-natural: after scale_by_lut_entry 0x103a88aa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_103a8910(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0) {
    iVar1 = 0x40;
  }
  else {
    iVar1 = (int)((uint)*(ushort *)(param_1 + 0x114) * 0x40) >> 8;
    if (iVar1 == 0) {
      iVar1 = 1;
    }
  }
  return iVar1;
}
