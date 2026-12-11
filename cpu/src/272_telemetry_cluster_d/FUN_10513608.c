/* @k10d FUN_10513608 @ 0x10513608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 80 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after set_param2_offset_1c_to_four 0x105135dc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10513608(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 7;
  iVar2 = 0;
  iVar1 = 0;
  do {
    *(int *)(iVar2 + param_2) = param_1 + iVar1;
    *(int *)(iVar2 + 4 + param_2) = param_1 + iVar1 + 0x8d8;
    *(int *)(iVar2 + 8 + param_2) = param_1 + iVar1 + 0x11b0;
    *(int *)(iVar2 + 0xc + param_2) = param_1 + iVar1 + 0x1a88;
    *(int *)(param_2 + iVar2 + 0x10) = param_1 + iVar1 + 0x2360;
    iVar1 = iVar1 + 0x2c38;
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + 0x14;
  } while (-1 < iVar3);
  return;
}
