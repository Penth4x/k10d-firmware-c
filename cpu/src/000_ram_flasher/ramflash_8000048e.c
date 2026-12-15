/* @k10d ramflash_8000048e @ 0x8000048e
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x8000048e, stored in the FLASHER transfer section
 *   (stock: flash 0x1000819a, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

undefined4 ramflash_8000048e(int param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (param_3 != 0) {
    iVar2 = 0;
    do {
      ramflash_80000508((undefined2 *)(param_1 + iVar2), (undefined2)((uint)*(ushort *)(param_2 + iVar2)));
      iVar1 = ramflash_80000524((ushort *)(param_1 + iVar2), (ushort)((uint)*(ushort *)(param_2 + iVar2)));
      if (iVar1 == 0) {
        return 2;
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 2;
    } while (uVar3 < param_3);
  }
  return 0;
}
