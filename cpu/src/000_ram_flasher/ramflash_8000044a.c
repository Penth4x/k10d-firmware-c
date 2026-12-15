/* @k10d ramflash_8000044a @ 0x8000044a
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x8000044a, stored in the FLASHER transfer section
 *   (stock: flash 0x10008156, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

undefined4 ramflash_8000044a(int param_1,int param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (param_3 != 0) {
    iVar1 = 0;
    do {
      if (*(short *)(iVar1 + param_1) != *(short *)(iVar1 + param_2)) {
        return 3;
      }
      uVar2 = uVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (uVar2 < param_3);
  }
  return 0;
}
