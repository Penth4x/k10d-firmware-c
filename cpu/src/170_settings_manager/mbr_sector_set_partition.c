/* @k10d mbr_sector_set_partition @ 0x1047f3fa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 112 bytes)
 * unit: 170_settings_manager (address-natural: after mbr_sector_set_boot_code 0x1047f3ce)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t mbr_sector_set_partition(int *param_1,uint param_2,int param_3)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  uVar1 = 0;
  if ((-1 < (int)param_2) && (param_2 < 4)) {
    iVar4 = param_2 * 0x10 + 0x1be;
    if (param_3 == 0) {
      puVar2 = (uint8_t *)(*param_1 + iVar4);
      *puVar2 = 0;
      puVar2[1] = 0;
      puVar2[2] = 0;
      puVar2[3] = 0;
      puVar2[4] = 0;
      puVar2[5] = 0;
      puVar2[6] = 0;
      puVar2[7] = 0;
      puVar2[8] = 0;
      puVar2[9] = 0;
      puVar2[10] = 0;
      puVar2[0xb] = 0;
      puVar2[0xc] = 0;
      puVar2[0xd] = 0;
      puVar2[0xe] = 0;
      puVar2[0xf] = 0;
      uVar1 = 1;
    }
    else {
      iVar3 = *param_1;
      iVar5 = 0x10;
      do {
        iVar5 = iVar5 + -1;
        *(uint8_t *)(iVar5 + iVar3 + iVar4) = *(uint8_t *)(iVar5 + param_3);
      } while (iVar5 != 0);
      uVar1 = 1;
    }
  }
  return uVar1;
}
