/* @k10d FUN_1053e6ee @ 0x1053e6ee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 100 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_update_status 0x1053e63e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_1053e6ee(int param_1,int *param_2)

{
  int *piVar1;
  uint32_t uVar2;
  uint uVar3;
  
  if (_DAT_800149fc/*SDRAM*/ == 0) {
    uVar2 = 0xfffffda7;
  }
  else {
    uVar3 = 0;
    do {
      piVar1 = (int *)((int)_DAT_800149fc/*SDRAM*/ + uVar3 * 0x1c);
      if (*piVar1 == 1) {
        for (piVar1 = (int *)piVar1[(uint)*(ushort *)(param_1 + 10) * 2 + 4]; piVar1 != (int *)0x0;
            piVar1 = (int *)piVar1[5]) {
          if ((*piVar1 == *param_2) && (piVar1[1] == param_2[1])) {
            return 0xfffffe0a;
          }
        }
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x14);
    uVar2 = 0;
  }
  return uVar2;
}
