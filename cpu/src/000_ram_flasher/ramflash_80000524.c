/* @k10d ramflash_80000524 @ 0x80000524
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80000524, stored in the FLASHER transfer section
 *   (stock: flash 0x10008230, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

undefined4 ramflash_80000524(volatile ushort *param_1,ushort param_2)

{
  undefined4 uVar1;
  undefined2 uStack_a;
  
  uVar1 = 1;
  do {
    uStack_a = *param_1;
    if ((uStack_a & 0x80) == (param_2 & 0x80)) {
      uStack_a = 0;
      break;
    }
  } while ((uStack_a & 0x20) == 0);
  if (((uStack_a & 0x20) != 0) && ((*param_1 & 0x80) != (param_2 & 0x80))) {
    ramflash_800004da();
    uVar1 = 0;
  }
  return uVar1;
}
