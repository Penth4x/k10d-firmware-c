/* @k10d cluster_map_count_set @ 0x1047e4e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 170_settings_manager (address-natural: after cluster_map_find_prev 0x1047e4a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int cluster_map_count_set(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  if (*param_1 != 0) {
    iVar2 = 0;
    if (0 < param_1[1]) {
      do {
        if (*(char *)(*param_1 + iVar2) == '\x01') {
          iVar1 = iVar1 + 1;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < param_1[1]);
    }
  }
  return iVar1;
}
