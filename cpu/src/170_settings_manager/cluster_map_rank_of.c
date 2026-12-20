/* @k10d cluster_map_rank_of @ 0x1047e4aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 60 bytes)
 * unit: 170_settings_manager (address-natural: after cluster_map_find_prev 0x1047e4a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int cluster_map_rank_of(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *param_1;
  iVar1 = 0;
  if ((iVar3 != 0) && (iVar2 = 0, 0 < param_1[1])) {
    do {
      if (*(char *)(iVar3 + iVar2) == '\x01') {
        iVar1 = iVar1 + 1;
      }
      if (iVar2 == param_2) {
        if (*(char *)(iVar3 + iVar2) != '\x01') {
          return -1;
        }
        return iVar1;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < param_1[1]);
  }
  return -1;
}
