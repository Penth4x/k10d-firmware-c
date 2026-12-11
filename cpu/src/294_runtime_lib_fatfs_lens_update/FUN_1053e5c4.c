/* @k10d FUN_1053e5c4 @ 0x1053e5c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 72 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after free_linked_list_nodes 0x1053e5a2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_1053e5c4(int param_1,short *param_2)

{
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  
  *param_2 = 0;
  if (_DAT_800149fc/*SDRAM*/ == 0) {
    uVar1 = 0xfffffda7;
  }
  else {
    uVar2 = 0;
    iVar3 = 0;
    do {
      if ((*(int *)((int)_DAT_800149fc/*SDRAM*/ + iVar3) == 1) && (((int *)((int)_DAT_800149fc/*SDRAM*/ + iVar3))[2] == param_1)
         ) {
        *param_2 = *param_2 + 1;
      }
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 0x1c;
    } while (uVar2 < 0x14);
    uVar1 = 0;
  }
  return uVar1;
}
